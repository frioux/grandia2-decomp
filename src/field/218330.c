#include "common.h"

extern f32 D_00249460[3];

void LightSetSpecThreshold(f32 x, f32 y, f32 z) {
    D_00249460[0] = x;
    D_00249460[1] = y;
    D_00249460[2] = z;
}
