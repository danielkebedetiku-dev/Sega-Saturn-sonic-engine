#ifndef STAGE_RENDER_H
#define STAGE_RENDER_H

#include "../core/fusion_types.h"
#include "../camera/camera.h"

void fusion_render_init(FusionPlayer *p);
void fusion_render_scene(FusionPlayer *p, const FusionCamera *cam);

#endif
