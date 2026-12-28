#include "common.h"

extern f32 *D_00246F24;
extern f32 *D_00246F28;

/* Solves for the second derivatives of a cubic spline with knots h apart. */
void MapSplineSolve(s32 h, f32 *y, s32 n, f32 *m) {
    s32 i;
    f32 r;

    n--;
    for (i = 1; i < n; i++) {
        m[i] = ((y[i + 1] - y[i]) / ((double)h * h) - (y[i] - y[i - 1]) / ((double)h * h)) * 6.0;
        D_00246F24[i] = 1.0f;
        D_00246F28[i] = 4.0f;
    }
    D_00246F28[n] = 1.0f;
    D_00246F24[n] = 1.0f;
    m[n] = 0.0f;
    D_00246F28[n - 1] += 1.0;
    D_00246F24[1] /= D_00246F28[1];
    m[1] /= D_00246F28[1];
    for (i = 2; i <= n; i++) {
        r = 1.0 / (D_00246F28[i] - D_00246F24[i - 1]);
        D_00246F24[i] *= r;
        m[i] = (m[i] - m[i - 1]) * r;
    }
    for (i = n - 1; i > 0; i--) {
        m[i] -= m[i + 1] * D_00246F24[i];
    }
    m[0] = 0.0f;
    m[n] = 0.0f;
}
