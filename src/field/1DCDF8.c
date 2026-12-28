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

extern Tri *D_00238DF0;
extern Vec4 D_00246E78[];

f32 func_00214870(f32);
void func_001DC380(Tri *);


/* Adds the triangle of three of the collected points to the list. */
void func_001DCDF8(s32 attr, s32 a, s32 b, s32 c) {
    f32 *p;
    f32 *d;
    f32 x, y, z, ax, ay, az, bx, by, bz, nx, ny, nz, s;

    p = &D_00246E78[a].x;
    x = *p++;
    y = *p++;
    z = *p;
    d = &D_00238DF0->p0.x;
    *d++ = x;
    *d++ = y;
    *d = z;
    p = &D_00246E78[b].x;
    ax = *p++ - x;
    ay = *p++ - y;
    az = *p - z;
    d = &D_00238DF0->e1.x;
    *d++ = ax;
    *d++ = ay;
    *d = az;
    p = &D_00246E78[c].x;
    bx = *p++ - x;
    by = *p++ - y;
    bz = *p - z;
    d = &D_00238DF0->e2.x;
    *d++ = bx;
    *d++ = by;
    *d = bz;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    D_00238DF0->attr = attr;
    s = func_00214870(nx * nx + ny * ny + nz * nz);
    d = &D_00238DF0->n.x;
    nx *= s;
    ny *= s;
    nz *= s;
    *d++ = nx;
    *d++ = ny;
    *d = nz;
    func_001DC380(D_00238DF0);
}
