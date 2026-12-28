/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union { f32 value; u32 word; } ieee_float_shape_type;
s32 finitef(f32 x) {
    u32 ix;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    return (s32)((u32)((ix & 0x7fffffff) - 0x7f800000) >> 31);
}
