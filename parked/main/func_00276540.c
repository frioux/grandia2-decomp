/* score 5: the disc shifts v1 (the u16 copy) into v0 for the high nibble. */
#include "common.h"

u32 func_00276540(f32 v) {
    s32 whole;
    u16 low;
    s32 hi;

    whole = v;
    hi = (u16)((u16)whole << 4);
    low = whole;
    v -= low;
    v *= 15.0f;
    if (v >= 0.0f) {
        return hi | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
