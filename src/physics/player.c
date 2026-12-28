#include "player.h"

/* Beräknar markhöjd och lutning för zonens ramper och plattformar */
static FIXED get_zone_floor_height(FIXED x, FIXED z, ANGLE *out_pitch) {
    int ix = x >> 16;
    int iz = z >> 16;
    *out_pitch = 0;

    /* Ramp 1: Uppförsbacke längs Z = 80..200, X = -40..40 */
    if (ix >= -40 && ix <= 40 && iz >= 80 && iz <= 200) {
        *out_pitch = DEGtoANG(-18);
        return INT_TO_FX((iz - 80) / 3);
    }
    /* Hög platå efter Ramp 1: Z = 200..320, X = -45..45 */
    if (ix >= -45 && ix <= 45 && iz > 200 && iz <= 320) {
        return INT_TO_FX(40);
    }
    /* Ramp 2: Nedförsbacke Z = 320..440, X = -40..40 */
    if (ix >= -40 && ix <= 40 && iz > 320 && iz <= 440) {
        *out_pitch = DEGtoANG(18);
        return INT_TO_FX((440 - iz) / 3);
    }

    return 0;
}

void fusion_player_init(FusionPlayer *p) {
    p->pos.x = INT_TO_FX(0);
    p->pos.y = INT_TO_FX(15);
    p->pos.z = INT_TO_FX(0);

    p->vel.x = 0;
    p->vel.y = 0;
    p->vel.z = 0;

    p->up_dir.x = 0;
    p->up_dir.y = INT_TO_FX(1);
    p->up_dir.z = 0;

    p->yaw = 0;
    p->pitch = 0;
    p->roll = 0;

    /* Fysikvärden anpassade från Sonic R (FIXED 16.16) */
    p->ground_speed = 0;
    p->top_speed    = FLOAT_TO_FX(7.0f);
    p->accel        = FLOAT_TO_FX(0.20f);
    p->friction     = FLOAT_TO_FX(0.08f);

    p->rings = 0;
    p->cd_assets_ok = 0;
    p->grounded = false;
    p->spinning = false;
    p->mode = MODE_3D_OPEN;
}

void fusion_player_update(FusionPlayer *p) {
    FIXED sin_yaw, cos_yaw;
    FIXED forward_x, forward_z;
    FIXED slope_factor;
    FIXED floor_y;
    ANGLE floor_pitch = 0;

    /* 1. Styrning & Svängradie (Sonic R race_update.c) */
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
        if (p->ground_speed > p->friction) {
            p->ground_speed -= p->friction;
        } else if (p->ground_speed < -p->friction) {
            p->ground_speed += p->friction;
        } else {
            p->ground_speed = 0;
        }
    }

    /* Spin Dash / Rullning (C-knappen) */
    if (jo_is_pad1_key_down(JO_KEY_C) && p->grounded) {
        p->spinning = true;
        if (p->ground_speed < FLOAT_TO_FX(4.5f)) {
            p->ground_speed = FLOAT_TO_FX(5.2f);
        }
    }

    /* 3. Lutningsfysik (Sonic R ground_collision.c) */
    if (p->grounded && p->pitch != 0) {
        slope_factor = FX_MUL(slSin(p->pitch), FLOAT_TO_FX(0.24f));
        if (p->spinning) {
            slope_factor = FX_MUL(slope_factor, FLOAT_TO_FX(1.5f));
        }
        p->ground_speed += slope_factor;
    }

    /* 4. Hopp (A-knappen) */
    if (jo_is_pad1_key_down(JO_KEY_A) && p->grounded) {
        p->vel.y = FLOAT_TO_FX(4.6f);
        p->grounded = false;
        p->spinning = true;
    }

    /* 5. Beräkna 3D-rörelsevektor */
    sin_yaw = slSin(p->yaw);
    cos_yaw = slCos(p->yaw);

    forward_x = FX_MUL(sin_yaw, p->ground_speed);
    forward_z = FX_MUL(cos_yaw, p->ground_speed);

    if (p->mode == MODE_XTREME_GRAVITY) {
        FIXED sin_roll = slSin(p->roll);
        FIXED cos_roll = slCos(p->roll);
        p->up_dir.x = -sin_roll;
        p->up_dir.y = cos_roll;
        p->up_dir.z = 0;

        p->pos.x += FX_MUL(forward_x, cos_roll);
        p->pos.y += FX_MUL(forward_x, sin_roll);
        p->pos.z += forward_z;
    } else {
        p->up_dir.x = 0;
        p->up_dir.y = INT_TO_FX(1);
        p->up_dir.z = 0;

        p->pos.x += forward_x;
        p->pos.z += forward_z;
    }

    /* 6. Gravitation & Zon-markkollision (inkl. ramper och platåer) */
    floor_y = get_zone_floor_height(p->pos.x, p->pos.z, &floor_pitch);
    p->pitch = floor_pitch;

    if (!p->grounded) {
        p->vel.y -= FLOAT_TO_FX(0.24f);
        p->pos.y += p->vel.y;
    }

    if (p->pos.y <= floor_y + INT_TO_FX(2) && p->vel.y <= 0 && p->mode != MODE_XTREME_GRAVITY) {
        p->pos.y = floor_y;
        p->vel.y = 0;
        p->grounded = true;
        if (p->ground_speed < FLOAT_TO_FX(1.5f)) {
            p->spinning = false;
        }
    } else if (p->pos.y > floor_y + INT_TO_FX(4) && p->mode != MODE_XTREME_GRAVITY) {
        p->grounded = false;
    }

    /* Special Stage (Sonic 3D Blast): tunnelgränser & konstant fart */
    if (p->mode == MODE_3DBLAST_SPECIAL) {
        if (p->pos.x > INT_TO_FX(40))  p->pos.x = INT_TO_FX(40);
        if (p->pos.x < INT_TO_FX(-40)) p->pos.x = INT_TO_FX(-40);
        if (p->ground_speed < FLOAT_TO_FX(3.5f)) {
            p->ground_speed = FLOAT_TO_FX(3.5f);
        }
    }
}
