/* 5: the disc shifts v1 (the whole part) into v0 for the high nibble. */
#include "common.h"

u32 func_00276540(f32 v) {
    s32 whole = v;
    u16 hi = whole << 4;
    u16 low = whole;

    v -= low;
    v *= 15.0f;
    if (v >= 0.0f) {
        whole = hi;
        return whole | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
