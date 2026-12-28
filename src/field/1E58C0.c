#include "common.h"

extern f32 *mapSplineStepLengths;

f32 MapSplineEval(s32, f32 *, s32, f32 *, s32);

/* The length of each step of a spline, for moving along it at a set speed. */
void MapSplineStepLengths(s32 h, f32 **y, s32 n, f32 **m) {
    f32 px, py, pz;
    f32 x, yy, z;
    f32 dx, dy, dz;
    f32 d;
    s32 i;

    px = MapSplineEval(h, y[0], n, m[0], 0);
    py = MapSplineEval(h, y[1], n, m[1], 0);
    pz = MapSplineEval(h, y[2], n, m[2], 0);
    for (i = 0; i < (n - 1) * h; i++) {
        if (i != (n - 1) * h - 1) {
            x = MapSplineEval(h, y[0], n, m[0], i + 1);
            yy = MapSplineEval(h, y[1], n, m[1], i + 1);
            z = MapSplineEval(h, y[2], n, m[2], i + 1);
        } else {
            x = y[0][n - 1];
            yy = y[1][n - 1];
            z = y[2][n - 1];
        }
        dx = x - px;
        dy = yy - py;
        dz = z - pz;
        d = (*(f32 (**)(f32))0x101994)(dx * dx + dy * dy + dz * dz);
        mapSplineStepLengths[i] = d;
        px = x;
        py = yy;
        pz = z;
    }
}
