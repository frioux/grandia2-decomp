#include "common.h"

s32 func_002826D0(f32, f32 *);
f32 func_00283D10(f32, f32);
f32 func_002847B8(f32, f32, int);
f32 func_0027EB90(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 func_0027EB90(f32 x) {
    f32 y[2];
    f32 z = 0.0f;
    s32 n;
    s32 ix;

    do {                                        ieee_float_shape_type gf_u;             gf_u.value = ( x);                       (ix) = gf_u.word;                    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return func_002847B8(x, z, 0);
    } else if (ix >= 0x7f800000) {
        return x - x;
    } else {
        n = func_002826D0(x, y);
        switch (n & 3) {
        case 0:
            return func_002847B8(y[0], y[1], 1);
        case 1:
            return func_00283D10(y[0], y[1]);
        case 2:
            return -func_002847B8(y[0], y[1], 1);
        default:
            return -func_00283D10(y[0], y[1]);
        }
    }
}
