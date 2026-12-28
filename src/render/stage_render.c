#include "stage_render.h"

#define MAX_RINGS 20

typedef struct {
    FIXED x;
    FIXED y;
    FIXED z;
    bool collected;
} ZoneRing;

static ZoneRing zone_rings[MAX_RINGS];

/* 3D-meshar för Sonic (huvud, kropp, skor) */
static jo_3d_quad sonic_head[6];
static jo_vertice sonic_head_v[24] = JO_3D_CUBE_VERTICES(8);

static jo_3d_quad sonic_body[6];
static jo_vertice sonic_body_v[24] = JO_3D_CUBE_VERTICES(6);

static jo_3d_quad sonic_shoe[6];
static jo_vertice sonic_shoe_v[24] = JO_3D_CUBE_VERTICES(4);

/* 3D-meshar för Zon (schackrutigt golv, ramper, platå, ringar & palmer) */
static jo_3d_quad tile_light;
static jo_3d_quad tile_dark;
static jo_vertice tile_v[4] = JO_3D_PLANE_VERTICES(32);

static jo_3d_quad ramp_quad;
static jo_vertice ramp_v[4] = JO_3D_PLANE_VERTICES(80);

static jo_3d_quad ring_quad;
static jo_vertice ring_v[4] = JO_3D_PLANE_VERTICES(6);

static jo_3d_quad palm_trunk[6];
static jo_vertice palm_trunk_v[24] = JO_3D_CUBE_VERTICES(6);

static jo_3d_quad palm_leaf[6];
static jo_vertice palm_leaf_v[24] = JO_3D_CUBE_VERTICES(18);

static void draw_box(jo_3d_quad *box) {
    int i;
    for (i = 0; i < 6; i++) {
        jo_3d_draw(&box[i]);
    }
}

void fusion_render_init(FusionPlayer *p) {
    int i;

    /* Kontrollera att Z-Tremes Sonic-modell finns monterad på Saturn-skivan */
    if (jo_fs_file_exists("MODELS/SONIC.ZTP") || jo_fs_file_exists("SONIC.ZTP")) {
        p->cd_assets_ok = 1;
    }

    /* Skapa 3D-Sonic (Blå huvud & kropp + Röda skor) */
    jo_3d_create_cube(sonic_head, sonic_head_v);
    jo_3d_create_cube(sonic_body, sonic_body_v);
    jo_3d_create_cube(sonic_shoe, sonic_shoe_v);
    for (i = 0; i < 6; i++) {
        jo_3d_set_color(&sonic_head[i], JO_COLOR_Blue);
        jo_3d_set_color(&sonic_body[i], JO_COLOR_Blue);
        jo_3d_set_color(&sonic_shoe[i], JO_COLOR_Red);
    }

    /* Schackrutigt Green Hill / Resort Island-golv */
    jo_3d_create_plane(&tile_light, tile_v);
    jo_3d_set_color(&tile_light, JO_COLOR_Green);

    jo_3d_create_plane(&tile_dark, tile_v);
    jo_3d_set_color(&tile_dark, JO_COLOR_Yellow);

    /* Ramp- och platåytor */
    jo_3d_create_plane(&ramp_quad, ramp_v);
    jo_3d_set_color(&ramp_quad, JO_COLOR_Yellow);

    /* Guldringar & Palmer */
    jo_3d_create_plane(&ring_quad, ring_v);
    jo_3d_set_color(&ring_quad, JO_COLOR_Yellow);

    jo_3d_create_cube(palm_trunk, palm_trunk_v);
    jo_3d_create_cube(palm_leaf, palm_leaf_v);
    for (i = 0; i < 6; i++) {
        jo_3d_set_color(&palm_trunk[i], JO_COLOR_Red);
        jo_3d_set_color(&palm_leaf[i], JO_COLOR_Green);
    }

    /* Placera ut 20 guldringar längs banan, uppför rampen och på platån */
    for (i = 0; i < MAX_RINGS; i++) {
        zone_rings[i].collected = false;
        zone_rings[i].x = 0;
        zone_rings[i].z = INT_TO_FX(30 + i * 22);
        if (i >= 3 && i <= 8) {
            /* Ringar uppför Ramp 1 */
            zone_rings[i].y = INT_TO_FX(6 + (i - 3) * 6);
        } else if (i > 8 && i <= 14) {
            /* Ringar uppe på platån */
            zone_rings[i].y = INT_TO_FX(46);
        } else {
            zone_rings[i].y = INT_TO_FX(6);
        }
    }
}

void fusion_render_scene(FusionPlayer *p, const FusionCamera *cam) {
    int i, gx, gz;
    static ANGLE ring_spin = 0;
    static ANGLE run_cycle = 0;

    FIXED base_x = (p->pos.x >> 21) << 21;
    FIXED base_z = (p->pos.z >> 21) << 21;
    int tile_idx_x = (p->pos.x >> 21);
    int tile_idx_z = (p->pos.z >> 21);

    ring_spin += DEGtoANG(8);
    if (p->ground_speed != 0) {
        run_cycle += DEGtoANG(22);
    }

    jo_3d_push_matrix();
    {
        /* Kameratransformation (inkl. Sonic X-treme World Rotation) */
        slRotZ(-p->roll);
        slRotY(-p->yaw);
        slTranslate(-cam->pos.x, -cam->pos.y, -cam->pos.z);

        /* 1. Schackrutig 3D-zon runt spelaren */
        for (gx = -3; gx <= 3; gx++) {
            for (gz = -2; gz <= 5; gz++) {
                jo_3d_push_matrix();
                {
                    slTranslate(
                        base_x + INT_TO_FX(gx * 32),
                        0,
                        base_z + INT_TO_FX(gz * 32)
                    );
                    slRotX(DEGtoANG(90));
                    if (((tile_idx_x + gx + tile_idx_z + gz) & 1) == 0) {
                        jo_3d_draw(&tile_light);
                    } else {
                        jo_3d_draw(&tile_dark);
                    }
                }
                jo_3d_pop_matrix();
            }
        }

        /* 2. Zonens 3D-Ramper & Platå (Z = 80..440) */
        /* Ramp 1 (Uppförsbacke) */
        jo_3d_push_matrix();
        {
            slTranslate(0, INT_TO_FX(20), INT_TO_FX(140));
            slRotX(DEGtoANG(72));
            jo_3d_draw(&ramp_quad);
        }
        jo_3d_pop_matrix();

        /* Hög platå */
        jo_3d_push_matrix();
        {
            slTranslate(0, INT_TO_FX(40), INT_TO_FX(260));
            slRotX(DEGtoANG(90));
            jo_3d_draw(&ramp_quad);
        }
        jo_3d_pop_matrix();

        /* Ramp 2 (Nedförsbacke) */
        jo_3d_push_matrix();
        {
            slTranslate(0, INT_TO_FX(20), INT_TO_FX(380));
            slRotX(DEGtoANG(108));
            jo_3d_draw(&ramp_quad);
        }
        jo_3d_pop_matrix();

        /* 3. Palmer längs banan */
        for (i = 0; i < 6; i++) {
            FIXED side = (i & 1) ? INT_TO_FX(55) : INT_TO_FX(-55);
            FIXED pz = INT_TO_FX(50 + i * 75);

            jo_3d_push_matrix();
            {
                slTranslate(side, INT_TO_FX(15), pz);
                draw_box(palm_trunk);
                slTranslate(0, INT_TO_FX(16), 0);
                slRotY(DEGtoANG(45));
                draw_box(palm_leaf);
            }
            jo_3d_pop_matrix();
        }

        /* 4. Snurrande Guldringar + Kollision */
        for (i = 0; i < MAX_RINGS; i++) {
            if (!zone_rings[i].collected) {
                FIXED dx = p->pos.x - zone_rings[i].x;
                FIXED dy = (p->pos.y + INT_TO_FX(6)) - zone_rings[i].y;
                FIXED dz = p->pos.z - zone_rings[i].z;

                if (dx > INT_TO_FX(-10) && dx < INT_TO_FX(10) &&
                    dy > INT_TO_FX(-12) && dy < INT_TO_FX(12) &&
                    dz > INT_TO_FX(-10) && dz < INT_TO_FX(10)) {
                    zone_rings[i].collected = true;
                    p->rings++;
                } else {
                    jo_3d_push_matrix();
                    {
                        slTranslate(zone_rings[i].x, zone_rings[i].y, zone_rings[i].z);
                        slRotY(ring_spin + DEGtoANG(i * 15));
                        jo_3d_draw(&ring_quad);
                    }
                    jo_3d_pop_matrix();
                }
            }
        }

        /* 5. Spelaren (3D-Sonic med animerade röda skor eller spinnboll) */
        jo_3d_push_matrix();
        {
            slTranslate(p->pos.x, p->pos.y, p->pos.z);
            slRotY(p->yaw);
            slRotZ(p->roll);
            slRotX(p->pitch);

            if (p->spinning) {
                static ANGLE spin_angle = 0;
                spin_angle += DEGtoANG(28);
                slTranslate(0, INT_TO_FX(6), 0);
                slRotX(spin_angle);
                draw_box(sonic_head);
            } else {
                FIXED foot_offset = slSin(run_cycle) >> 14;

                /* Vänster & Höger röd sko */
                jo_3d_push_matrix();
                slTranslate(INT_TO_FX(-3), INT_TO_FX(2), INT_TO_FX(foot_offset));
                draw_box(sonic_shoe);
                jo_3d_pop_matrix();

                jo_3d_push_matrix();
                slTranslate(INT_TO_FX(3), INT_TO_FX(2), INT_TO_FX(-foot_offset));
                draw_box(sonic_shoe);
                jo_3d_pop_matrix();

                /* Blå kropp & huvud */
                jo_3d_push_matrix();
                slTranslate(0, INT_TO_FX(6), 0);
                draw_box(sonic_body);
                slTranslate(0, INT_TO_FX(6), 0);
                draw_box(sonic_head);
                jo_3d_pop_matrix();
            }
        }
        jo_3d_pop_matrix();
    }
    jo_3d_pop_matrix();
}
