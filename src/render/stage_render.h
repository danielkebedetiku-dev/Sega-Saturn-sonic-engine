#ifndef STAGE_RENDER_H
#define STAGE_RENDER_H

#include "../core/fusion_types.h"
#include "../camera/camera.h"

void fusion_render_init(void);
void fusion_render_scene(const FusionPlayer *p, const FusionCamera *cam);

#endif
