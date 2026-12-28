#include <jo/jo.h>
#include "core/fusion_types.h"
#include "physics/player.h"
#include "camera/camera.h"
#include "render/stage_render.h"

static FusionPlayer player;
static FusionCamera camera;

static void main_game_loop(void) {
    if (jo_is_pad1_key_down(JO_KEY_L)) {
        player.mode = MODE_3D_OPEN;
        player.roll = 0;
    } else if (jo_is_pad1_key_down(JO_KEY_R)) {
        player.mode = MODE_XTREME_GRAVITY;
    } else if (jo_is_pad1_key_down(JO_KEY_Z)) {
        player.mode = MODE_3DBLAST_SPECIAL;
        player.roll = 0;
    }

    if (player.mode == MODE_XTREME_GRAVITY) {
        if (jo_is_pad1_key_pressed(JO_KEY_X)) player.roll += DEGtoANG(2);
        if (jo_is_pad1_key_pressed(JO_KEY_Y)) player.roll -= DEGtoANG(2);
    }

    fusion_player_update(&player);
    fusion_camera_update(&camera, &player);
    fusion_render_scene(&player, &camera);

    /* VDP2 HUD */
    jo_printf(1, 1, "SONIC FUSION  RINGS:%2d  CD:%s",
              player.rings,
              player.cd_assets_ok ? "OK" : "BUILT-IN");

    if (player.mode == MODE_3D_OPEN) {
        jo_printf(1, 2, "ZONE: RESORT / JADE GULLY 3D ");
    } else if (player.mode == MODE_XTREME_GRAVITY) {
        jo_printf(1, 2, "ZONE: X-TREME GRAVITY (X/Y)  ");
    } else {
        jo_printf(1, 2, "ZONE: 3D BLAST SPECIAL STAGE ");
    }

    jo_printf(1, 3, "SPD:%2d  POS:(%d,%d,%d)      ",
              player.ground_speed >> 16,
              player.pos.x >> 16,
              player.pos.y >> 16,
              player.pos.z >> 16);
}

void jo_main(void) {
    jo_core_init(JO_COLOR_DarkBlue);

    fusion_player_init(&player);
    fusion_camera_init(&camera);
    fusion_render_init(&player);

    jo_core_add_callback(main_game_loop);
    jo_core_run();
}
