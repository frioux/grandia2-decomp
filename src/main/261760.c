#include "common.h"

extern s32 njCnkShapeInterpolate(s32, s32, s32);
extern s32 njCnkShapeMotion;

s32 njCnkShapeGetVertex(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    volatile u8 unused; /* the frame on the disc has room for one more */

    if (njCnkShapeMotion == 0) {
        return 0;
    }
    if (arg0 != 0) {
        result = njCnkShapeInterpolate(0x10, arg0, arg2);
    }
    if (arg1 != 0) {
        result |= njCnkShapeInterpolate(0x20, arg1, arg2) * 2;
    }
    return result;
}
