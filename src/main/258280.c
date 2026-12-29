#include "common.h"

extern void njDrawPrimitive2D(s32, f32, s32, s32, s32);

void njDrawLine3D(s32 a, s32 b, s32 c) {
    njDrawPrimitive2D(7, 0.0f, a, b, c);
}
