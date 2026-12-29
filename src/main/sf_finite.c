/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

s32 finitef(f32 x) {
    u32 ix;
    GET_FLOAT_WORD(ix, x);
    return (s32)((u32)((ix & 0x7fffffff) - 0x7f800000) >> 31);
}
