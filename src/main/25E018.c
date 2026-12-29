#include "common.h"

extern f32 SpecOffset[3];

void SpecSetOffset(f32 x, f32 y, f32 z) {
    SpecOffset[0] = z;
    SpecOffset[1] = y;
    SpecOffset[2] = x;
}
