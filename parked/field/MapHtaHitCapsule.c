/* score 2875. Vectors are read and written through shared pointers p and q (the
 * unused y of each triple is what makes p a register of its own). Open: on the
 * disc q too is reloaded (a0 = w->a, then v1 = w->a, each read again), here it
 * folds into w and the second read reuses the first. */
#include "common.h"
#include "slots.h"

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

f32 InvSqrt(f32);
s32 MapCollPushCircle(f32 *, f32, f32 *, f32 *, f32);

s32 MapHtaHitCapsule(f32 *pos, f32 *v, Shape *o, f32 r) {
    Fence *w = &o->fence;
    f32 *p, *q;
    f32 x, y, z;
    f32 dx, dy, dz, len, d;
    f32 rx, ry, rz, nx, nz, mx, my, mz, ax, ay, az, t;

    p = pos;
    x = *p++;
    y = *p++;
    z = *p;
    x -= o->pos[0];
    y -= o->pos[1];
    z -= o->pos[2];
    if (!(w->a[1] - 30.0f < y) && !(w->b[1] - 30.0f < y)) {
        return 0;
    }
    if (!(y < w->a[1] + w->height) && !(y < w->b[1] + w->height)) {
        return 0;
    }
    p = w->a;
    q = w->b;
    dx = *q++;
    dy = *q++;
    dz = *q;
    dx -= *p++;
    dy -= *p++;
    dz -= *p;
    d = dx * dx + dz * dz;
    len = sqrtf(d);
    d = InvSqrt(d);
    dx *= d;
    dz *= d;
    do {
        q = w->a;
        rx = x - *q++;
        ry = y - *q++;
        rz = z - *q;
    } while (0);
    p = w->a;
    ax = *p++;
    ay = *p++;
    az = *p;
    nx = -dz;
    nz = dx;
    d = rx * nx + rz * nz;
    if (d < 0.0f) {
        nz = -nz;
        nx = dz;
    }
    p = v;
    mx = *p++;
    my = *p++;
    mz = *p;
    mx += rx;
    my += ry;
    mz += rz;
    d = mx * nx + mz * nz;
    if (r < d) {
        return 0;
    }
    t = mx * dx + mz * dz;
    if (len < t) {
        p = D_00246E28;
        *p++ = o->pos[0] + w->b[0];
        *p++ = 0.0f;
        *p = o->pos[2] + w->b[2];
        return MapCollPushCircle(D_00246E28, 0.0f, v, pos, r);
    }
    if (t < 0.0f) {
        p = D_00246E28;
        *p++ = o->pos[0] + w->a[0];
        *p++ = 0.0f;
        *p = o->pos[2] + w->a[2];
        return MapCollPushCircle(D_00246E28, 0.0f, v, pos, r);
    }
    rx = x - ax;
    ry = y - ay;
    rz = z - az;
    d = __builtin_fabsf(nx * rx + nz * rz) - r;
    if (0.0f < d) {
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        t = __builtin_fabsf(nx * rx + nz * rz);
        if (__builtin_fabsf(t) < 0.001f) {
            d = 0.0f;
        } else {
            d /= t;
        }
        mx = d * rx;
        mz = d * rz;
        d = 1.0f - d;
        rx *= d;
        rz *= d;
        len = dx * rx + dz * rz;
        rx = dx * len;
        rz = dz * len;
        p = v;
        *p++ = mx + rx;
        p++;
        *p = mz + rz;
    } else {
        d = __builtin_fabsf(d);
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        len = rx * dx + rz * dz;
        nx *= d;
        nz *= d;
        rx = dx * len;
        rz = dz * len;
        rx += nx;
        rz += nz;
        p = v;
        *p++ = rx;
        p++;
        *p = rz;
    }
    return 2;
}
