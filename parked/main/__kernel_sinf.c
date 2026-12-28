/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
/* score 65 */
#include "common.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 __kernel_sinf(f32 x, f32 y, int iy) {
    f32 z, r, v;
    s32 ix;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (ix) = gf_u.word; } while (0);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if ((int)x == 0) return x;
    }
    z = x * x;
    v = z * x;
    r = (8.3333337680e-03f) + z * ((-1.9841270114e-04f) + z * ((2.7557314297e-06f) + z * ((-2.5050759689e-08f) + z * (1.5896910177e-10f))));
    if (iy == 0) return x + v * ((-1.6666667163e-01f) + z * r);
    else return x - ((z * ((5.0000000000e-01f) * y - v * r) - y) - v * (-1.6666667163e-01f));
}
