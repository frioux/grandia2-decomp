/* score about 5500. The shape of the code is right; the registers and the order of the
 * first loads differ. */
#include "common.h"

typedef struct Fence {
    f32 a[3];
    f32 b[3];
    f32 height;
} Fence;

typedef struct Shape {
    u8 pad0[0x14];
    f32 pos[3];
    u8 pad20[0x34];
    Fence fence;
} Shape;

extern f32 D_00246E28[3];

f32 func_00214870(f32);
s32 func_001DF588(f32 *, f32 *, f32 *, f32, f32);

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

/* Keeps a circle moving by v from pos off an upright fence. */
s32 func_001E0100(f32 *pos, f32 *v, Shape *o, f32 r) {
    Fence *w = &o->fence;
    f32 *p, *a, *b;
    f32 x, y, z;
    f32 dx, dz, len;
    f32 rx, rz, nx, nz, mx, mz;
    f32 d, t, m;

    p = pos;
    x = *p++;
    y = p[0];
    z = p[1];
    x -= o->pos[0];
    y -= o->pos[1];
    z -= o->pos[2];
    if (!(w->a[1] - 30.0f < y) && !(w->b[1] - 30.0f < y)) {
        return 0;
    }
    if (!(y < w->a[1] + w->height) && !(y < w->b[1] + w->height)) {
        return 0;
    }
    a = w->a;
    b = a + 3;
    dz = b[2] - a[2];
    dx = b[0] - a[0];
    d = dx * dx + dz * dz;
    len = SQRT(d);
    d = func_00214870(d);
    dx *= d;
    dz *= d;
    a = w->a;
    rz = z - a[2];
    rx = x - a[0];
    a = w->a;
    nx = -dz;
    nz = dx;
    d = rx * nx + rz * nz;
    if (d < 0.0f) {
        nz = -nz;
        nx = dz;
    }
    mz = v[2] + rz;
    mx = v[0] + rx;
    d = mx * nx + mz * nz;
    if (r < d) {
        return 0;
    }
    t = mx * dx + mz * dz;
    if (len < t) {
        D_00246E28[0] = o->pos[0] + w->b[0];
        D_00246E28[1] = 0.0f;
        D_00246E28[2] = o->pos[2] + w->b[2];
        return func_001DF588(D_00246E28, v, pos, 0.0f, r);
    }
    if (t < 0.0f) {
        D_00246E28[0] = o->pos[0] + w->a[0];
        D_00246E28[1] = 0.0f;
        D_00246E28[2] = o->pos[2] + w->a[2];
        return func_001DF588(D_00246E28, v, pos, 0.0f, r);
    }
    d = __builtin_fabsf(nx * (x - a[0]) + nz * (z - a[2])) - r;
    if (0.0f < d) {
        f32 vx, vz, ax, az;

        vz = v[2];
        vx = v[0];
        m = __builtin_fabsf(nx * vx + nz * vz);
        if (__builtin_fabsf(m) < 0.001f) {
            d = 0.0f;
        } else {
            d = d / m;
        }
        ax = d * vx;
        az = d * vz;
        d = 1.0f - d;
        vz = d * vz;
        vx = d * vx;
        len = dx * vx + dz * vz;
        v[2] = az + dz * len;
        v[0] = ax + dx * len;
    } else {
        d = __builtin_fabsf(d);
        len = v[0] * dx + v[2] * dz;
        v[2] = dz * len + nz * d;
        v[0] = dx * len + nx * d;
    }
    return 2;
}
