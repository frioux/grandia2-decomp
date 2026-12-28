/* score 240. A branch delay slot and one compare are filled differently. */
#include "common.h"

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct MapPolyTri {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    f32 e2[3];
    f32 normal[3];
} MapPolyTri;

/* The height of a triangle's plane under a point, held within its corners on
 * steep ones. */
static inline f32 Max(f32 a, f32 b) {
    if (a < b) {
        a = b;
    }
    return a;
}

f32 func_001DEEE0(VuVec3 *a, MapPolyTri *p) {
    f32 ny, an, dz, z, dx, lo, hi, nx, nz, y, h, mx, mn;
    s32 unused[4]; /* the original frame has room for it */

    ny = p->normal[1];
    dx = a->x - p->v0[0];
    lo = p->e1[1];
    an = __builtin_fabsf(ny);
    hi = p->e2[1];
    nx = p->normal[0];
    nz = p->normal[2];
    y = p->v0[1];
    dz = a->z - p->v0[2];

    if (an >= 0.6427876f) {
        h = -(nx * dx + nz * dz) / ny;
        return h + y;
    }
    z = 0.0f;
    if (an < 0.17f) {
        h = z;
        if (z < lo) {
            h = lo;
        }
        if (h < hi) {
            h = hi;
        }
        return h + y;
    }
    h = -(nx * dx + nz * dz) / ny;
    mx = z;
    if (z < lo) {
        mx = lo;
    }
    if (mx < hi) {
        mx = hi;
    }
    if (mx < h) {
        return mx + y;
    }
    mn = 0.0f;
    if (lo < 0.0f) {
        mn = lo;
    }
    if (hi < mn) {
        mn = hi;
    }
    if (h < mn) {
        return mn + y;
    }
    return h + y;
}
