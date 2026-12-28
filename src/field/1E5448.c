#include "common.h"

/* A cubic spline with knots h apart: its value at x. */
f32 func_001E5448(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;
    f32 a = k * h - x;
    f32 b = x - (k - 1) * h;
    f32 m0 = m[k - 1];
    f32 m1 = m[k];

    return (m0 * a * a * a + m1 * b * b * b + (y[k - 1] * 6.0 - hh * m0) * a + (y[k] * 6.0 - hh * m1) * b) / (h * 6.0);
}
