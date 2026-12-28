/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;
#define GET_HIGH_WORD(i, d) do { ieee_double_shape_type gh_u; gh_u.value = (d); (i) = gh_u.parts.msw; } while (0)

double __kernel_sin(double, double, s32);
double __kernel_cos(double, double);
s32 __ieee754_rem_pio2(double, double *);
double dpsub(double, double);

double sin(double x) {
    double y[2], z = 0.0;
    s32 n, ix;
    GET_HIGH_WORD(ix, x);
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb) return __kernel_sin(x, z, 0);
    else if (ix >= 0x7ff00000) return x - x;
    else {
        n = __ieee754_rem_pio2(x, y);
        switch (n & 3) {
        case 0: return __kernel_sin(y[0], y[1], 1);
        case 1: return __kernel_cos(y[0], y[1]);
        case 2: return -__kernel_sin(y[0], y[1], 1);
        default:
            return -__kernel_cos(y[0], y[1]);
        }
    }
}
