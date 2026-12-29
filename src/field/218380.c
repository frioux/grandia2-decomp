#include "common.h"

extern f32 gLightSpecOffset[3];

void LightSetSpecOffset(f32 x, f32 y, f32 z) {
    gLightSpecOffset[0] = x;
    gLightSpecOffset[1] = y;
    gLightSpecOffset[2] = z;
}
