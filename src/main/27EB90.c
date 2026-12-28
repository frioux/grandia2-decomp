/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 __ieee754_rem_pio2f(f32, f32 *);
f32 __kernel_cosf(f32, f32);
f32 __kernel_sinf(f32, f32, int);
f32 sinf(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 sinf(f32 x) {
    f32 y[2];
    f32 z = 0.0f;
    s32 n;
    s32 ix;

    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return __kernel_sinf(x, z, 0);
    } else if (ix >= 0x7f800000) {
        return x - x;
    } else {
        n = __ieee754_rem_pio2f(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_sinf(y[0], y[1], 1);
        case 1:
            return __kernel_cosf(y[0], y[1]);
        case 2:
            return -__kernel_sinf(y[0], y[1], 1);
        default:
            return -__kernel_cosf(y[0], y[1]);
        }
    }
}
