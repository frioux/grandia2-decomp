#include "common.h"

/* The area under a cubic spline's piece around x. */
f32 MapSplineSegIntegral(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;

    return h * ((y[k] + y[k - 1]) - hh * (m[k - 1] + m[k]) * 0.0833333333) * 0.5;
}
