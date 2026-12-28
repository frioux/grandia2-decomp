/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 floorf(f32 x) {
    s32 i0, j0;
    u32 i;

    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (i0) = gf_u.word; } while (0);
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (1.0e30f + x > 0.0f) {
                if (i0 >= 0) {
                    i0 = 0;
                } else if ((i0 & 0x7fffffff) != 0) {
                    i0 = 0xbf800000;
                }
            }
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) {
                return x;
            }
            if (1.0e30f + x > 0.0f) {
                if (i0 < 0) {
                    i0 += (0x00800000) >> j0;
                }
                i0 &= (~i);
            }
        }
    } else {
        if (j0 == 0x80) {
            return x + x;
        } else {
            return x;
        }
    }
    do { ieee_float_shape_type sf_u; sf_u.word = ( i0); (x) = sf_u.value; } while (0);
    return x;
}
