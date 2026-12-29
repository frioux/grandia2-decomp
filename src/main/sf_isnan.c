/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

s32 isnanf(f32 x) {
    s32 ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    ix = 0x7f800000 - ix;
    return (s32)(((u32)(ix)) >> 31);
}
