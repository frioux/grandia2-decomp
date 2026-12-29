#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct Tri {
    s32 kind;
    Vec3 p0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    u8 pad34[8];
    s32 attr;
} Tri;

extern Tri *gMapPolyBoxTriangle;
extern Vec4 gMapPolyBoxPoints[];

f32 InvSqrt(f32);
void MapPolyAdd(Tri *);


/* Adds the triangle of three of the collected points to the list. */
void MapPolyAddTriangle(s32 attr, s32 a, s32 b, s32 c) {
    f32 *p;
    f32 *d;
    f32 x, y, z, ax, ay, az, bx, by, bz, nx, ny, nz, s;

    p = &gMapPolyBoxPoints[a].x;
    x = *p++;
    y = *p++;
    z = *p;
    d = &gMapPolyBoxTriangle->p0.x;
    *d++ = x;
    *d++ = y;
    *d = z;
    p = &gMapPolyBoxPoints[b].x;
    ax = *p++ - x;
    ay = *p++ - y;
    az = *p - z;
    d = &gMapPolyBoxTriangle->e1.x;
    *d++ = ax;
    *d++ = ay;
    *d = az;
    p = &gMapPolyBoxPoints[c].x;
    bx = *p++ - x;
    by = *p++ - y;
    bz = *p - z;
    d = &gMapPolyBoxTriangle->e2.x;
    *d++ = bx;
    *d++ = by;
    *d = bz;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    gMapPolyBoxTriangle->attr = attr;
    s = InvSqrt(nx * nx + ny * ny + nz * nz);
    d = &gMapPolyBoxTriangle->n.x;
    nx *= s;
    ny *= s;
    nz *= s;
    *d++ = nx;
    *d++ = ny;
    *d = nz;
    MapPolyAdd(gMapPolyBoxTriangle);
}
