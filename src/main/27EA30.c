/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

f32 copysignf(f32, f32);
f32 scalbnf(f32, s32);
typedef union { f32 value; u32 word; } ieee_float_shape_type;
f32 scalbnf(f32 x, s32 n) {
    s32 k, ix;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    k = (ix & 0x7f800000) >> 23;
    if (k == 0) {
        if ((ix & 0x7fffffff) == 0) return x;
        x *= 3.355443200e+07f;
        do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
        k = ((ix & 0x7f800000) >> 23) - 25;
        if (n < -50000) return 1.0e-30f * x;
    }
    if (k == 0xff) return x + x;
    k = k + n;
    if (k > 0xfe) return 1.0e+30f * copysignf(1.0e+30f, x);
    if (k > 0) {
        do { ieee_float_shape_type sf_u; sf_u.word = ( (ix & 0x807fffff) | (k << 23)); (x) = sf_u.value; } while (0);
        return x;
    }
    if (k <= -25) {
        if (n > 50000)
            return 1.0e+30f * copysignf(1.0e+30f, x);
        else
            return 1.0e-30f * copysignf(1.0e-30f, x);
    }
    k += 25;
    do { ieee_float_shape_type sf_u; sf_u.word = ( (ix & 0x807fffff) | (k << 23)); (x) = sf_u.value; } while (0);
    return x * 2.9802322388e-08f;
}
