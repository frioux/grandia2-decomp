#include "common.h"

extern void thMotionGetValue(s32, s32, s32);

void njGetCnkMotionPosition(s32 a, s32 b) {
    thMotionGetValue(1, a, b);
}
