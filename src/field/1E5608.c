#include "common.h"

/* The slope of a cubic spline at x. */
f32 MapSplineEvalDeriv(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;
    s32 a = k * h - x;
    s32 b = x - (k - 1) * h;
    f32 a2 = a * a;
    f32 b2 = b * b;
#define m0 m[k - 1]
#define m1 m[k]

    return (m0 * (hh - a2 * 3.0) + m1 * (b2 * 3.0 - hh) + (y[k] - y[k - 1]) * 6.0) / (h * 6.0);
}
