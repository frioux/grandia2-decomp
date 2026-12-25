/* permuter best, score 5 (it may carry permuter constructs). */
#include "common.h"

u32 func_00255940(f32 v) {
    s32 whole = v;
    u16 low = whole;
    u32 hi = (u16) (whole << 4);
    v -= low;
    v *= 15.0f;
    if (v >= 0.0f) {
        return hi | ((u16) ((s32) (v + 0.5f)));
    }
    return (u16) (hi | ((s32) (v - 0.5f)));
}
