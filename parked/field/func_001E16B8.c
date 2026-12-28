/* score 480. The float registers of the three distance tests are numbered differently. */
#include "common.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Area {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0xC];
    f32 pos[3];
    u8 pad20[0x24];
    f32 scale[3];
    u8 pad50[4];
    Vec3 a;
    Vec3 b;
} Area;
f32 func_00214870(f32);

s32 EvtAreaHitCapsule(f32 *pos, f32 r, Area *a) {
    Vec4 p;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 len2;
    f32 inv;
    f32 len;
    f32 t;
    f32 *va = &a->a.x;
    f32 *vb = &a->b.x;
    p.x = pos[0] - a->pos[0];
    p.y = pos[1] - a->pos[1];
    p.z = pos[2] - a->pos[2];
    if (a->flags & 8) {
        f32 s = a->scale[0];
        va[0] *= s;
        va[1] *= s;
        va[2] *= s;
        vb[0] *= s;
        vb[1] *= s;
        vb[2] *= s;
    }
    dx = a->b.x - a->a.x;
    dy = a->b.y - a->a.y;
    dz = a->b.z - a->a.z;
    ex = p.x - a->a.x;
    ey = p.y - a->a.y;
    ez = p.z - a->a.z;
    len2 = ((dx * dx) + (dy * dy)) + (dz * dz);
    inv = func_00214870(len2);
    len = (*((f32 (**)(f32)) 0x101994))(len2);
    t = (((dx * ex) + (dy * ey)) + (dz * ez)) * inv;
    if (len < t) {
        f32 x = p.x - a->a.x;
        f32 y = p.y - a->a.y;
        f32 z = p.z - a->a.z;
        if (((z * z) + ((x * x) + (y * y))) < (r * r)) {
            return 1;
        }
        return 0;
    }
    if (t < 0.0f) {
        f32 x = p.x - a->a.x;
        f32 y = p.y - a->a.y;
        f32 z = p.z - a->a.z;
        if (((z * z) + ((x * x) + (y * y))) < (r * r)) {
            return 1;
        }
        return 0;
    }
    t *= inv;
    {
        f32 x = ex - (dx * t);
        f32 y = ey - (dy * t);
        f32 z = ez - (dz * t);
        if ((r * r) < ((z * z) + ((x * x) + (y * y)))) {
            return 0;
        }
    }
    return 1;
}
