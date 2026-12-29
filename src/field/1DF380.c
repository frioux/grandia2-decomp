#include "common.h"
#pragma cc 991111-01

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;
typedef struct BorderWall {
    VuVec3 *p0;
    VuVec3 *p1;
    f32 dx;
    f32 dz;
    f32 len;
} BorderWall;
extern f32 gMapWallEndPoint[];

s32 MapCollPushCircle(f32 *, f32, VuVec3 *, VuVec3 *, f32);

/* Keeps a circle of radius r moving by v from pos on its side of a wall. */
s32 MapBorderSlideWall(BorderWall *w, VuVec3 *v, VuVec3 *pos, f32 r) {
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    f32 nx;
    f32 rx;
    f32 rz;
    f32 nz;
    f32 t;
    f32 s;
    f32 d;
    f32 ex;
    f32 ez;
    f32 a;
    f32 b;
    f32 vx;
    f32 vz;
    f32 *p;
    dz = w->dz;
    dx = w->dx;
    p = (f32 *)w->p0;
    px = p[0];
    rx = pos->x - px;
    pz = p[2];
    rz = pos->z - pz;
    nx = -dz;
    nz = dx;
    t = (rx * nx) + (rz * nz);
    if (t < 0.0f) {
        nz = -nz;
        nx = dz;
    }
    vx = v->x;
    vz = v->z;
    ex = vx + rx;
    ez = vz + rz;
    t = (ex * nx) + (ez * nz);
    if (r < t) {
        return 0;
    }
    t = w->len;
    s = (ex * dx) + (ez * dz);
    if (t < s) {
        p = gMapWallEndPoint;
        *p++ = px + dx * t;
        *p++ = 0.0f;
        *p = pz + dz * t;
        return MapCollPushCircle(p - 2, 0.0f, v, pos, r);
    }
    if (s < 0.0f) {
        p = gMapWallEndPoint;
        *p++ = px + dx * t;
        *p++ = 0.0f;
        *p = pz + dz * t;
        return MapCollPushCircle(p - 2, 0.0f, v, pos, r);
    }
    s = __builtin_fabsf((nx * rx) + (nz * rz));
    d = s - r;
    do { /* matching quirk */
        if (d > 0.0f) {
            s = __builtin_fabsf((nx * vx) + (nz * vz));
            if (__builtin_fabsf(s) < 0.001f) {
                d = 0.0f;
            } else {
                d = d / s;
            }
            ex = d * vx;
            ez = d * vz;
            d = 1.0f - d;
            b = d * vx;
            a = d * vz;
            t = (dx * b) + (dz * a);
            b = dx * t;
            a = dz * t;
            v->z = ez + a;
            v->x = ex + b;
        } else {
            d = __builtin_fabsf(d);
            t = (vx * dx) + (vz * dz);
            b = dx * t;
            a = dz * t;
            b = b + (nx * d);
            a = a + (nz * d);
            v->z = a;
            v->x = b;
        }
    } while (0);
    return 1;
}
