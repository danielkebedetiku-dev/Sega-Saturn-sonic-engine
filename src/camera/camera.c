#include "camera.h"

static jo_camera jo_cam;

void fusion_camera_init(FusionCamera *cam) {
    cam->pos.x = 0;
    cam->pos.y = INT_TO_FX(25);
    cam->pos.z = INT_TO_FX(-60);
    cam->dist  = INT_TO_FX(55);
    cam->height = INT_TO_FX(22);

    jo_3d_camera_init(&jo_cam);
}

void fusion_camera_update(FusionCamera *cam, const FusionPlayer *p) {
    FusionVec3 desired;
    FIXED sin_yaw = slSin(p->yaw);
    FIXED cos_yaw = slCos(p->yaw);

    if (p->mode == MODE_3DBLAST_SPECIAL) {
        /* Sonic 3D Blast Special Stage: fast kamera bakom spelaren i tunneln */
        desired.x = FX_MUL(p->pos.x, FLOAT_TO_FX(0.5f));
        desired.y = p->pos.y + INT_TO_FX(28);
        desired.z = p->pos.z - INT_TO_FX(65);
    } else {
        /* Sonic R elastisk 3D-kamera som släpar mjukt i kurvor */
        desired.x = p->pos.x - FX_MUL(sin_yaw, cam->dist);
        desired.y = p->pos.y + cam->height;
        desired.z = p->pos.z - FX_MUL(cos_yaw, cam->dist);
    }

    /* Mjuk interpolation (lerp 25 % per bildruta) */
    cam->pos.x += (desired.x - cam->pos.x) >> 2;
    cam->pos.y += (desired.y - cam->pos.y) >> 2;
    cam->pos.z += (desired.z - cam->pos.z) >> 2;

    cam->target.x = p->pos.x;
    cam->target.y = p->pos.y + INT_TO_FX(8);
    cam->target.z = p->pos.z;

    /* Uppdatera Jo Engines 3D-kamera */
    jo_3d_camera_set_viewpoint(&jo_cam, cam->pos.x >> 16, cam->pos.y >> 16, cam->pos.z >> 16);
    jo_3d_camera_set_target(&jo_cam, cam->target.x >> 16, cam->target.y >> 16, cam->target.z >> 16);
    jo_3d_camera_look_at(&jo_cam);
}
