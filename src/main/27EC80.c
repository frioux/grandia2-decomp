#include "common.h"

s32 func_002826D0(f32, f32 *);
f32 func_002848C0(f32, f32, int);
f32 func_0027EC80(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 func_0027EC80(f32 x) {
    f32 y[2];
    f32 z = 0.0f;
    s32 n;
    s32 ix;

    do {                                        ieee_float_shape_type gf_u;             gf_u.value = ( x);                       (ix) = gf_u.word;                    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fda) {
        return func_002848C0(x, z, 1);
    } else if (ix >= 0x7f800000) {
        return x - x;
    } else {
        n = func_002826D0(x, y);
        return func_002848C0(y[0], y[1], 1 - ((n & 1) << 1));
    }
}
