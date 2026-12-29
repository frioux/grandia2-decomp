#include "common.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Area {
    u8 pad0[7];
    u8 flags;
    u8 pad8[4];
    Model *link;
    u8 pad10[4];
    f32 pos[3];
    u8 pad20[0x24];
    f32 scale[3];
    u8 pad50[4];
    f32 ofs[3];
    f32 radius;
    f32 height;
} Area;

void VecSubEvtArea(Vec4 *, Vec4 *, Vec4 *);
void VecScale3EvtArea(Vec4 *, f32);
f32 VuVecDot(Vec4 *, Vec4 *);
f32 InvSqrt(f32);

/* Says whether a sphere at pos touches a cylinder-shaped area. */
s32 EvtAreaHitCylinder(Vec4 *pos, Area *a, f32 r) {
    Vec4 d, axis, closest, low, top, base;
    f32 radius, height, inv, t;
    s8 flags;

    flags = a->flags;
    radius = a->radius;
    height = a->height;
    base.x = a->pos[0];
    base.y = a->pos[1];
    base.z = a->pos[2];
    if (a->link != 0) {
        base.x += a->link->pos[0];
        base.y += a->link->pos[1];
        base.z += a->link->pos[2];
    }
    low.x = base.x + a->ofs[0];
    low.y = base.y + a->ofs[1];
    low.z = base.z + a->ofs[2];
    /* a turned area (4) gets no turning here: both ways are the same */
    if (flags & 4) {
        if (flags & 8) {
            radius *= a->scale[0];
            height *= a->scale[1];
        }
        top.x = low.x;
        top.y = low.y + height;
        top.z = low.z;
    } else {
        if (flags & 8) {
            radius *= a->scale[0];
            height *= a->scale[1];
        }
        top.x = low.x;
        top.y = low.y + height;
        top.z = low.z;
    }
    VecSubEvtArea(&axis, pos, &low);
    VecSubEvtArea(&d, &top, &low);
    d.w = 0.0f;
    inv = VuVecDot(&d, &d);
    height = sqrtf(inv);
    inv = InvSqrt(inv);
    axis.w = 0.0f;
    t = VuVecDot(&d, &axis) * inv;
    if (height < t) {
        return 0;
    }
    if (t < 0.0f) {
        return 0;
    }
    r += radius;
    VecScale3EvtArea(&d, t * inv);
    VecSubEvtArea(&closest, &axis, &d);
    closest.w = 0.0f;
    r *= r;
    if (r < VuVecDot(&closest, &closest)) {
        return 0;
    }
    return 1;
}
