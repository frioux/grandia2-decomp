/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"
#pragma cc 991111-01

f32 modff(f32 x, f32 *iptr) {
    s32 i0, j0;
    u32 i;
    GET_FLOAT_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            SET_FLOAT_WORD(*iptr, i0 & 0x80000000);
            return x;
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) {
                u32 ix;
                *iptr = x;
                GET_FLOAT_WORD(ix, x);
                SET_FLOAT_WORD(x, ix & 0x80000000);
                return x;
            } else {
                SET_FLOAT_WORD(*iptr, i0 & (~i));
                return x - *iptr;
            }
        }
    } else {
        u32 ix;
        *iptr = x * 1.0f;
        GET_FLOAT_WORD(ix, x);
        SET_FLOAT_WORD(x, ix & 0x80000000);
        return x;
    }
}
