/* 135: the disc keeps the whole part in v1 and its shifted copy in v0. */
#include "common.h"

u32 func_00276540(f32 v) {
    u16 whole = v;
    u16 hi = whole << 4;

    v -= whole;
    v *= 15.0f;
    if (v >= 0.0f) {
        return hi | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
