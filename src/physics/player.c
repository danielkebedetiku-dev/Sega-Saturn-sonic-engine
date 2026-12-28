#include "player.h"

void fusion_player_init(FusionPlayer *p) {
    p->pos.x = INT_TO_FX(0);
    p->pos.y = INT_TO_FX(10);
    p->pos.z = INT_TO_FX(0);

    p->vel.x = 0;
    p->vel.y = 0;
    p->vel.z = 0;

    /* Normal gravitation (pekar nedåt; up_dir pekar uppåt) */
    p->up_dir.x = 0;
    p->up_dir.y = INT_TO_FX(1);
    p->up_dir.z = 0;

    p->yaw = 0;
    p->pitch = 0;
    p->roll = 0;

    /* Fysikvärden anpassade från Sonic R (konverterat till FIXED 16.16) */
    p->ground_speed = 0;
    p->top_speed    = FLOAT_TO_FX(6.5f);
    p->accel        = FLOAT_TO_FX(0.18f);
    p->friction     = FLOAT_TO_FX(0.08f);

    p->grounded = false;
    p->spinning = false;
    p->mode = MODE_3D_OPEN;
}

void fusion_player_update(FusionPlayer *p) {
    FIXED sin_yaw, cos_yaw;
    FIXED forward_x, forward_z;
    FIXED slope_factor;

    /* 1. Styrning & Svängradie (inspirerad av Sonic R race_update.c) */
    if (jo_is_pad1_key_pressed(JO_KEY_LEFT)) {
        p->yaw += DEGtoANG(3);
    }
    if (jo_is_pad1_key_pressed(JO_KEY_RIGHT)) {
        p->yaw -= DEGtoANG(3);
    }

    /* 2. Acceleration, Broms & Spinn */
    if (jo_is_pad1_key_pressed(JO_KEY_UP) || jo_is_pad1_key_pressed(JO_KEY_B)) {
        p->ground_speed += p->accel;
        if (p->ground_speed > p->top_speed) {
            p->ground_speed = p->top_speed;
        }
    } else if (jo_is_pad1_key_pressed(JO_KEY_DOWN)) {
        p->ground_speed -= p->accel;
        if (p->ground_speed < -p->top_speed / 2) {
            p->ground_speed = -p->top_speed / 2;
        }
    } else {
        /* Naturlig markfriktion */
        if (p->ground_speed > p->friction) {
            p->ground_speed -= p->friction;
        } else if (p->ground_speed < -p->friction) {
            p->ground_speed += p->friction;
        } else {
            p->ground_speed = 0;
        }
    }

    /* Spinn-dash / Rullning (C-knappen) */
    if (jo_is_pad1_key_down(JO_KEY_C) && p->grounded) {
        p->spinning = true;
        if (p->ground_speed < FLOAT_TO_FX(4.0f)) {
            p->ground_speed = FLOAT_TO_FX(4.5f);
        }
    }

    /* 3. Lutningsfysik (från Sonic R ground_collision.c) */
    if (p->grounded && p->pitch != 0) {
        slope_factor = FX_MUL(slSin(p->pitch), FLOAT_TO_FX(0.22f));
        if (p->spinning) {
            slope_factor = FX_MUL(slope_factor, FLOAT_TO_FX(1.5f));
        }
        p->ground_speed -= slope_factor;
    }

    /* 4. Hopp (A-knappen) */
    if (jo_is_pad1_key_down(JO_KEY_A) && p->grounded) {
        p->vel.y = FLOAT_TO_FX(4.2f);
        p->grounded = false;
        p->spinning = true;
    }

    /* 5. Beräkna 3D-rörelsevektor med SGL:s sin/cos-tabeller */
    sin_yaw = slSin(p->yaw);
    cos_yaw = slCos(p->yaw);

    forward_x = FX_MUL(sin_yaw, p->ground_speed);
    forward_z = FX_MUL(cos_yaw, p->ground_speed);

    if (p->mode == MODE_XTREME_GRAVITY) {
        /* Sonic X-treme World Rotation: roterar rörelse- och gravitationsplan */
        FIXED sin_roll = slSin(p->roll);
        FIXED cos_roll = slCos(p->roll);
        p->up_dir.x = -sin_roll;
        p->up_dir.y = cos_roll;
        p->up_dir.z = 0;

        p->pos.x += FX_MUL(forward_x, cos_roll);
        p->pos.y += FX_MUL(forward_x, sin_roll);
        p->pos.z += forward_z;
    } else {
        /* Standard 3D-rörelse (Sonic R + Z-Treme) */
        p->up_dir.x = 0;
        p->up_dir.y = INT_TO_FX(1);
        p->up_dir.z = 0;

        p->pos.x += forward_x;
        p->pos.z += forward_z;
    }

    /* 6. Gravitation & Enkel markkollision (y = 0) */
    if (!p->grounded) {
        p->vel.y -= FLOAT_TO_FX(0.24f);
        p->pos.y += p->vel.y;
    }

    if (p->pos.y <= 0 && p->mode != MODE_XTREME_GRAVITY) {
        p->pos.y = 0;
        p->vel.y = 0;
        p->grounded = true;
        p->spinning = false;
    }

    /* Special Stage (Sonic 3D Blast): begränsa sidled i korridoren */
    if (p->mode == MODE_3DBLAST_SPECIAL) {
        if (p->pos.x > INT_TO_FX(40))  p->pos.x = INT_TO_FX(40);
        if (p->pos.x < INT_TO_FX(-40)) p->pos.x = INT_TO_FX(-40);
        /* Konstant framåtdriv i specialbanan */
        if (p->ground_speed < FLOAT_TO_FX(3.0f)) {
            p->ground_speed = FLOAT_TO_FX(3.0f);
        }
    }
}
