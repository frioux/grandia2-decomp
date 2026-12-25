/* score 430, 24 rows differ: 120 bytes against the disc's 124. */
#include "common.h"

u32 func_00255940(f32 x) {
    u32 whole = (u16)(s32)x;
    f32 frac = (x - (f32)(s32)whole) * 15.0f;

    if (frac >= 0.0f) {
        return (u16)(whole << 4) | (u16)(s32)(frac + 0.5f);
    }
    return (u16)((u16)(whole << 4) | (s32)(frac - 0.5f));
}

