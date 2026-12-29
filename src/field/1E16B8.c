#include "common.h"
#include "slots.h"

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
f32 InvSqrt(f32);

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
    f32 x, y, z;
    f32 *va = &a->a.x;
    f32 *vb = &a->b.x;
    p.x = pos[0] - a->pos[0];
    p.y = pos[1] - a->pos[1];
    p.z = pos[2] - a->pos[2];
    if (a->flags & 8) {
        z = a->scale[0];
        va[0] *= z;
        va[1] *= z;
        va[2] *= z;
        vb[0] *= z;
        vb[1] *= z;
        vb[2] *= z;
    }
    dx = a->b.x - a->a.x;
    dy = a->b.y - a->a.y;
    dz = a->b.z - a->a.z;
    ex = p.x - a->a.x;
    ey = p.y - a->a.y;
    ez = p.z - a->a.z;
    len2 = ((dx * dx) + (dy * dy)) + (dz * dz);
    inv = InvSqrt(len2);
    len = sqrtf(len2);
    z = (((dx * ex) + (dy * ey)) + (dz * ez)) * inv;
    if (len < z) {
        x = p.x;
        y = p.y;
        z = p.z;
        x -= a->a.x;
        y -= a->a.y;
        z -= a->a.z;
        if ((x * x + y * y + z * z) < (r * r)) {
            return 1;
        }
        return 0;
    }
    if (z < 0.0f) {
        x = p.x;
        y = p.y;
        z = p.z;
        x -= a->a.x;
        y -= a->a.y;
        z -= a->a.z;
        if ((x * x + y * y + z * z) < (r * r)) {
            return 1;
        }
        return 0;
    }
    z *= inv;
    {
        x = ex - (dx * z);
        y = ey - (dy * z);
        z = ez - (dz * z);
        if ((r * r) < (x * x + y * y + z * z)) {
            return 0;
        }
    }
    return 1;
}
