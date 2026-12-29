#include "common.h"
#pragma cc 991111-01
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

/* Keeps a circle of radius r moving by v from pos on its side of a wall (a fence
 * from a to b). Vectors are read and written through p and q. */
s32 MapHtaHitCapsule(f32 *pos, f32 *v, Shape *o, f32 r) {
    Fence *w = &o->fence;
    f32 *p, *q;
    f32 x, y, z;
    f32 dx, dy, dz, len, d, s;
    f32 rx, ry, rz, nx, nz, mx, my, mz, ax, ay, az, tx, tz;

    p = pos;
    q = o->pos;
    x = *p++;
    y = *p++;
    z = *p;
    x -= *q++;
    y -= *q++;
    z -= *q;
    do { /* matching quirk */
        if (!(w->a[1] - 30.0f < y) && !(w->b[1] - 30.0f < y)) {
            return 0;
        }
    } while (0);
    if (!(y < w->a[1] + w->height) && !(y < w->b[1] + w->height)) {
        return 0;
    }
    p = w->a;
    q = w->b;
    dx = *q++ - *p++;
    dy = *q++ - *p++;
    dz = *q - *p;
    d = dx * dx + dz * dz;
    len = sqrtf(d);
    d = InvSqrt(d);
    dx *= d;
    dz *= d;
    q = w->a;
    rx = x - *q++;
    ry = y - *q++;
    rz = z - *q;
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
    s = mx * dx + mz * dz;
    if (len < s) {
        p = D_00246E28;
        *p++ = o->pos[0] + w->b[0];
        *p++ = 0.0f;
        *p = o->pos[2] + w->b[2];
        return MapCollPushCircle(D_00246E28, 0.0f, v, pos, r);
    }
    if (s < 0.0f) {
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
        q = v;
        ry = *q++; /* matching quirk: read again, never used */
        s = __builtin_fabsf(nx * rx + nz * rz);
        if (__builtin_fabsf(s) < 0.001f) {
            d = 0.0f;
        } else {
            d /= s;
        }
        mx = d * rx;
        mz = d * rz;
        d = 1.0f - d;
        tx = d * rx;
        tz = d * rz;
        len = dx * tx + dz * tz;
        tx = dx * len;
        tz = dz * len;
        p = v;
        *p++ = mx + tx;
        p++;
        *p = mz + tz;
    } else {
        d = __builtin_fabsf(d);
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        len = rx * dx + rz * dz;
        tx = dx * len;
        tz = dz * len;
        tx = tx + nx * d;
        tz = tz + nz * d;
        p = v;
        *p++ = tx;
        p++;
        *p = tz;
    }
    return 2;
}
