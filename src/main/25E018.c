#include "common.h"

extern f32 D_002E7128[3];

void SpecSetOffset(f32 x, f32 y, f32 z) {
    D_002E7128[0] = z;
    D_002E7128[1] = y;
    D_002E7128[2] = x;
}
