/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union { f32 value; u32 word; } ieee_float_shape_type;
f32 copysignf(f32 x, f32 y) {
    u32 ix, iy;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    do { ieee_float_shape_type gf_u; gf_u.value = ( y); (iy) = gf_u.word; } while (0);
    do { ieee_float_shape_type sf_u; sf_u.word = ( (ix & 0x7fffffff) | (iy & 0x80000000)); (x) = sf_u.value; } while (0);
    return x;
}
