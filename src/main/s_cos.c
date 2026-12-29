/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

s32 __ieee754_rem_pio2(double, double *);
double __kernel_cos(double, double);
double __kernel_sin(double, double, int);
double cos(double);
double cos(double x) {
    double y[2];
    s32 n;
    s32 ix;

    GET_HIGH_WORD(ix, x);
    ix &= 0x7FFFFFFF;
    if (ix <= 0x3FE921FB) {
        return __kernel_cos(x, 0.0);
    } else if (ix >= 0x7FF00000) {
        return x - x;
    } else {
        n = __ieee754_rem_pio2(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_cos(y[0], y[1]);
        case 1:
            return 0.0 - __kernel_sin(y[0], y[1], 1);
        case 2:
            return 0.0 - __kernel_cos(y[0], y[1]);
        default:
            return __kernel_sin(y[0], y[1], 1);
        }
    }
}
