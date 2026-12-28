/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
/* score 140 */
#include "common.h"

typedef union  {
    f32 value;
    u32 word;
} ieee_float_shape_type;

f32 __kernel_cosf(f32 x, f32 y) {
    f32 a;
    f32 hz;
    f32 z;
    f32 r;
    f32 qx;
    s32 ix;
    do {
        ieee_float_shape_type gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    }
    while (0);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if (((int) x) == 0)
            return 1.0000000000e+00f;
    }
    z = x * x;
    r = z * (4.1666667908e-02f + (z * ((-1.3888889225e-03f) + (z * (2.4801587642e-05f + (z * ((-2.7557314297e-07f) + (z * (2.0875723372e-09f + (z * (-1.1359647598e-11f)))))))))));
    if (ix < 0x3e99999a)
        return 1.0000000000e+00f - ((((f32) 0.5) * z) - ((z * r) - (x * y)));
    else {
        do {
        }
        while (0);
        if (ix > 0x3f480000) {
            qx = (f32) 0.28125;
        } else {
            do {
                ieee_float_shape_type sf_u;
                sf_u.word = ix - 0x01000000;
                qx = sf_u.value;
            }
            while (0);
        }
        hz = (((f32) 0.5) * z) - qx;
        a = 1.0000000000e+00f - qx;
        return a - (hz - ((z * r) - (x * y)));
    }
}
