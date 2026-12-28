#include "common.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
s32 func_00285590(f32 x) {
    s32 ix;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    ix &= 0x7fffffff;
    ix = 0x7f800000 - ix;
    return (s32)(((u32)(ix)) >> 31);
}
