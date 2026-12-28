/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union { f32 value; u32 word; } ieee_float_shape_type;
f32 func_0027E748(f32 x) {
    s32 ix;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    do { ieee_float_shape_type sf_u; sf_u.word = ( ix & 0x7fffffff); (x) = sf_u.value; } while (0);
    return x;
}
