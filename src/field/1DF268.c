#include "common.h"

typedef struct Plane {
    s32 unk0;
    f32 p[3];
    f32 a[3];
    f32 b[3];
    f32 n[3];
} Plane;
f32 InvSqrt(f32);

s32 MapPolyPlaneTouchSphere(f32 *v, Plane *t, f32 d) {
    f32 x;
    f32 y;
    f32 z;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 s;
    f32 dot;
    f32 ax, ay, az, bx, by, bz;
    x = v[0];
    y = v[1];
    z = v[2];
    x -= t->p[0];
    y -= t->p[1];
    z -= t->p[2];
    ax = t->a[0];
    ay = t->a[1];
    az = t->a[2];
    bx = t->b[0];
    by = t->b[1];
    bz = t->b[2];
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    s = InvSqrt(((nx * nx) + (ny * ny)) + (nz * nz));
    nx *= s;
    ny *= s;
    nz *= s;
    t->n[0] = nx;
    t->n[1] = ny;
    t->n[2] = nz;
    dot = __builtin_fabsf(((x * nx) + (y * ny)) + (z * nz));
    if (d < dot) {
        return 0;
    }
    return 1;
}
