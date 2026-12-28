/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;
double __kernel_sin(double x, double y, int iy) {
    double z, r, v;
    s32 ix;
    do { ieee_double_shape_type gh_u; gh_u.value = ( x); (ix) = gh_u.parts.msw; } while (0);
    ix &= 0x7fffffff;
    if (ix < 0x3e400000) {
        if ((int)x == 0) return x;
    }
    z = x * x;
    v = z * x;
    r = 8.33333333332248946124e-03 + z * ( -1.98412698298579493134e-04 + z * (2.75573137070700676789e-06 + z * ( -2.50507602534068634195e-08 + z * 1.58969099521155010221e-10)));
    if (iy == 0) return x + v * ( -1.66666666666666324348e-01 + z * r);
    else return x - ((z * (5.00000000000000000000e-01 * y - v * r) - y) - v * -1.66666666666666324348e-01);
}
