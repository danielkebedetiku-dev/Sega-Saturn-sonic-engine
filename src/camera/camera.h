#ifndef CAMERA_H
#define CAMERA_H

#include "../core/fusion_types.h"

typedef struct {
    FusionVec3 pos;
    FusionVec3 target;
    FIXED dist;
    FIXED height;
} FusionCamera;

void fusion_camera_init(FusionCamera *cam);
void fusion_camera_update(FusionCamera *cam, const FusionPlayer *p);

#endif
