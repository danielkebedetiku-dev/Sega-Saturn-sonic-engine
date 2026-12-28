#include "stage_render.h"

static jo_3d_mesh player_mesh;
static jo_3d_quad floor_tile;
static jo_vertice floor_vertices[4] = JO_3D_PLANE_VERTICES(32);

void fusion_render_init(void) {
    /* Spelarens 3D-kub (VDP1 mesh) */
    jo_3d_create_cube(&player_mesh, JO_COLOR_Blue);

    /* Golvplatta (VDP1 quad – Saturns inbyggda polygonformat) */
    jo_3d_create_plane(&floor_tile, floor_vertices);
    jo_3d_set_color(&floor_tile, JO_COLOR_Green);
}

void fusion_render_scene(const FusionPlayer *p, const FusionCamera *cam) {
    int gx, gz;
    FIXED base_x = (p->pos.x >> 21) << 21;
    FIXED base_z = (p->pos.z >> 21) << 21;

    /* Applicera kameratransformationen (inklusive Sonic X-treme World Rotation roll) */
    jo_3d_push_matrix();
    {
        slRotZ(-p->roll);
        slRotY(-p->yaw);
        slTranslate(-cam->pos.x, -cam->pos.y, -cam->pos.z);

        /* 1. Rita rutnätsbaserat markplan runt spelaren (Z-Treme grid-culling princip) */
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
                    jo_3d_draw(&floor_tile);
                }
                jo_3d_pop_matrix();
            }
        }

        /* 2. Rita spelaren i 3D-världen */
        jo_3d_push_matrix();
        {
            slTranslate(p->pos.x, p->pos.y + INT_TO_FX(6), p->pos.z);
            slRotY(p->yaw);
            slRotZ(p->roll);
            if (p->spinning) {
                static ANGLE spin_angle = 0;
                spin_angle += DEGtoANG(25);
                slRotX(spin_angle);
            }
            jo_3d_mesh_draw(&player_mesh);
        }
        jo_3d_pop_matrix();
    }
    jo_3d_pop_matrix();
}
