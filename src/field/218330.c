#include "common.h"

extern f32 gLightSpecThreshold[3];

void LightSetSpecThreshold(f32 x, f32 y, f32 z) {
    gLightSpecThreshold[0] = x;
    gLightSpecThreshold[1] = y;
    gLightSpecThreshold[2] = z;
}
