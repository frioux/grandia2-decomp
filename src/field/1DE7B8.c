#include "common.h"

typedef struct Tri {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    f32 e2[3];
    f32 n[3];
} Tri;
extern s32 gMapCollFlags;

f32 InvSqrt(f32);
void DbgDrawTriangle(f32 *, f32 *, f32 *, u32);

/* Whether a circle of radius r at pos + move is over a triangle (any of its edges for a steep one). */
s32 MapPolyHitTest(f32 *pos, f32 *move, f32 r, Tri *t) {
    f32 a[4];
    f32 b[4];
    f32 px, py, pz;
    f32 e1x, e1y, e1z;
    f32 e2x, e2y, e2z;
    f32 nx, ny, nz;
    f32 tx, ty, tz;
    f32 inv, d, dist, dx, dy, dz;
    f32 *v0 = t->v0;
    f32 *p;

    p = pos;
    px = *p++;
    py = *p++;
    pz = *p;
    e1x = t->e1[0];
    e1y = t->e1[1];
    e1z = t->e1[2];
    e2x = t->e2[0];
    e2y = t->e2[1];
    e2z = t->e2[2];
    nx = t->n[0];
    ny = t->n[1];
    nz = t->n[2];
    p = move;
    px += *p++;
    py += *p++;
    pz += *p;
    px -= t->v0[0];
    py -= t->v0[1];
    pz -= t->v0[2];
    if (__builtin_fabsf(ny) < 0.2f) {
        d = nx * px + ny * py + nz * pz;
        if (d < 0.0f) {
            return 0;
        }
        if (r < d) {
            return 0;
        }
        tx = e1y * nz - e1z * ny;
        ty = e1z * nx - e1x * nz;
        tz = e1x * ny - e1y * nx;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        inv *= px * tx + py * ty + pz * tz;
        if (r < inv) {
            return 0;
        }
        tx = ny * e2z - nz * e2y;
        ty = nz * e2x - nx * e2z;
        tz = nx * e2y - ny * e2x;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        inv *= px * tx + py * ty + pz * tz;
        if (r < inv) {
            return 0;
        }
        px -= e1x;
        py -= e1y;
        pz -= e1z;
        dx = e2x - e1x;
        dy = e2y - e1y;
        dz = e2z - e1z;
        tx = dy * nz - dz * ny;
        ty = dz * nx - dx * nz;
        tz = dx * ny - dy * nx;
        inv = InvSqrt(tx * tx + ty * ty + tz * tz);
        dist = (px * tx + py * ty + pz * tz) * inv;
        if (r < dist) {
            return 0;
        }
    } else if (0.0f < ny) {
        tx = -e1z;
        tz = e1x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        tx = e2z;
        tz = -e2x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        inv = e2x - e1x;
        tz = e2z - e1z;
        tx = -tz;
        tz = inv;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
    } else {
        tx = e1z;
        tz = -e1x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        tx = -e2z;
        tz = e2x;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
        px -= e1x;
        pz -= e1z;
        tx = e2z - e1z;
        inv = e2x - e1x;
        tz = -inv;
        inv = InvSqrt(tx * tx + tz * tz);
        dist = (tx * px + tz * pz) * inv;
        if (r < dist) {
            return 0;
        }
    }
    if (gMapCollFlags != 0) {
        p = t->v0;
        a[0] = e1x + *p++;
        a[1] = e1y + *p++;
        a[2] = e1z + *p;
        p = t->v0;
        b[0] = e2x + *p++;
        b[1] = e2y + *p++;
        b[2] = e2z + *p;
        DbgDrawTriangle(v0, a, b, 0xFF00C0C0);
    }
    return 1;
}
