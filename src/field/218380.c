#include "common.h"

extern f32 D_00249470[3];

void LightSetSpecOffset(f32 x, f32 y, f32 z) {
    D_00249470[0] = x;
    D_00249470[1] = y;
    D_00249470[2] = z;
}
