/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma oldas
#pragma nobuiltin

s32 __ieee754_rem_pio2(double, double *);
s32 __kernel_rem_pio2(double *, double *, s32, s32, s32, const s32 *);
double fabs(double);
typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;
extern const s32 D_003FED60[];
extern const s32 D_003FEE68[];
s32 __ieee754_rem_pio2(double x, double *y) {
    double z, w, t, r, fn;
    double tx[3];
    s32 i, j, n, ix, hx;
    int e0, nx;
    u32 low;

    do { ieee_double_shape_type gh_u; gh_u.value = ( x); (hx) = gh_u.parts.msw; } while (0);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3fe921fb) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4002d97c) {
        if (hx > 0) {
            z = x - 1.57079632673412561417e+00;
            if (ix != 0x3ff921fb) {
                y[0] = z - (6.07710050650619224932e-11);
                y[1] = (z - y[0]) - (6.07710050650619224932e-11);
            } else {
                z -= (6.07710050630396597660e-11);
                y[0] = z - (2.02226624879595063154e-21);
                y[1] = (z - y[0]) - (2.02226624879595063154e-21);
            }
            return 1;
        } else {
            z = x + 1.57079632673412561417e+00;
            if (ix != 0x3ff921fb) {
                y[0] = z + (6.07710050650619224932e-11);
                y[1] = (z - y[0]) + (6.07710050650619224932e-11);
            } else {
                z += (6.07710050630396597660e-11);
                y[0] = z + (2.02226624879595063154e-21);
                y[1] = (z - y[0]) + (2.02226624879595063154e-21);
            }
            return -1;
        }
    }
    if (ix <= 0x413921fb) {
        t = fabs(x);
        n = (s32)(t * (6.36619772367581382433e-01) + (5.00000000000000000000e-01));
        fn = (double)n;
        r = t - fn * 1.57079632673412561417e+00;
        w = fn * (6.07710050650619224932e-11);
        if (n < 32 && ix != D_003FEE68[n - 1]) {
            y[0] = r - w;
        } else {
            u32 high;
            j = ix >> 20;
            y[0] = r - w;
            do { ieee_double_shape_type gh_u; gh_u.value = ( y[0]); (high) = gh_u.parts.msw; } while (0);
            i = j - ((high >> 20) & 0x7ff);
            if (i > 16) {
                t = r;
                w = fn * (6.07710050630396597660e-11);
                r = t - w;
                w = fn * (2.02226624879595063154e-21) - ((t - r) - w);
                y[0] = r - w;
                do { ieee_double_shape_type gh_u; gh_u.value = ( y[0]); (high) = gh_u.parts.msw; } while (0);
                i = j - ((high >> 20) & 0x7ff);
                if (i > 49) {
                    t = r;
                    w = fn * (2.02226624871116645580e-21);
                    r = t - w;
                    w = fn * (8.47842766036889956997e-32) - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }
    if (ix >= 0x7ff00000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    do { ieee_double_shape_type gl_u; gl_u.value = ( x); (low) = gl_u.parts.lsw; } while (0);
    do { ieee_double_shape_type sl_u; sl_u.value = (z); sl_u.parts.lsw = ( low); (z) = sl_u.value; } while (0);
    e0 = (int)((ix >> 20) - 1046);
    do { ieee_double_shape_type sh_u; sh_u.value = (z); sh_u.parts.msw = ( ix - ((s32)(e0 << 20))); (z) = sh_u.value; } while (0);
    for (i = 0; i < 2; i++) {
        tx[i] = (double)((s32)(z));
        z = (z - tx[i]) * 1.67772160000000000000e+07;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == 0.00000000000000000000e+00) nx--;
    n = __kernel_rem_pio2(tx, y, e0, nx, 2, D_003FED60);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
