#include "common.h"

extern void njDrawPrimitive2D(s32, s32, s32, s32);

void njDrawLine2D(s32 a, s32 b, s32 c) {
    njDrawPrimitive2D(5, a, b, c);
}
