#include "common.h"

extern void thMotionGetValue(s32, s32 *, s32);

void njGetCnkMotionRotate(s32 *out, s32 b) {
    s32 t[3];
    thMotionGetValue(2, t, b);
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}
