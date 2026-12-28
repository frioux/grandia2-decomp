/* score 2430. The radius moves to another register and the rest follows. */
#include "common.h"

typedef struct Face {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    f32 e2[3];
    f32 normal[3];
    s32 pad34[2];
    s32 attr;
} Face;

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

/* Keeps a sphere of radius r moving by v from pos in front of a face. */
s32 MapPolyWallSlide(f32 *pos, f32 *v, Face *face, f32 r) {
    f32 *p;
    f32 dx, dy, dz, before;
    f32 hx, hy, hz, rx, ry, rz;
    f32 nx, ny, nz, tx, tz, k, d;
    s32 unused[4]; /* the frame has room for it */

    p = pos;
    dx = *p++;
    dy = *p++;
    dz = *p;
    dx -= face->v0[0];
    dy -= face->v0[1];
    dz -= face->v0[2];
    nx = face->normal[0];
    ny = face->normal[1];
    nz = face->normal[2];
    d = dx * nx + dy * ny + dz * nz;
    before = d;
    if (before < 0.0f) {
        return 0;
    }
    p = v;
    hx = *p++;
    hy = *p++;
    hz = *p;
    d = (hx + dx) * nx + (hy + dy) * ny + (hz + dz) * nz;
    if (r < d) {
        return 0;
    }
    d = before;
    if (d < r) {
        f32 push = r - d;

        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        hy = ny * push;
        hz = nz * push;
        hx = nx * push;
    } else {
        f32 vn, t;

        p = v;
        vn = *p++ * nx;
        vn += *p++ * ny;
        vn += *p * nz;
        vn = __builtin_fabsf(vn);
        if (__builtin_fabsf(vn) < 0.01f) {
            return 0;
        }
        t = (d - r) / vn;
        p = v;
        hx = *p++;
        hy = *p++;
        hz = *p;
        p = v;
        rx = *p++;
        ry = *p++;
        rz = *p;
        hx *= t;
        hy *= t;
        hz *= t;
        t = 1.0f - t;
        rz *= t;
        rx *= t;
        ry *= t;
    }
    tx = -nz;
    tz = nx;
    if (rx * tx + rz * tz < 0.0f) {
        tx = -tx;
        tz = -nx;
    }
    k = 1.0f / SQRT(tx * tx + tz * tz);
    k *= (tx * rx + tz * rz) * k;
    p = v;
    *p++ = hx + tx * k;
    p[1] = hz + tz * k;
    p[0] = hy + ry;
    return face->attr;
}
