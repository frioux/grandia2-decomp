#include "common.h"

extern f32 gCamTiltFrames;

void CamTiltFramesSet(f32 value) {
    gCamTiltFrames = value;
}

f32 CamTiltFramesGet(void) {
    return gCamTiltFrames;
}
