/* score 745. The radius and r take each other's registers and one flag test is missing. */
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
    f32 radius, height, len2, len, t, inv;
    s8 flags;

    flags = a->flags;
    base.x = a->pos[0];
    base.y = a->pos[1];
    base.z = a->pos[2];
    radius = a->radius;
    height = a->height;
    if (a->link != 0) {
        base.x += a->link->pos[0];
        base.y += a->link->pos[1];
        base.z += a->link->pos[2];
    }
    if (flags & 4) {
    low.x = base.x + a->ofs[0];
    low.y = base.y + a->ofs[1];
    low.z = base.z + a->ofs[2];
    } else {
    low.x = base.x + a->ofs[0];
    low.y = base.y + a->ofs[1];
    low.z = base.z + a->ofs[2];
    }
    if (flags & 8) {
        radius *= a->scale[0];
        height *= a->scale[1];
    }
    top.x = low.x;
    top.z = low.z;
    top.y = low.y + height;
    VecSubEvtArea(&axis, pos, &low);
    VecSubEvtArea(&d, &top, &low);
    d.w = 0.0f;
    len2 = VuVecDot(&d, &d);
    height = sqrtf(len2);
    len2 = InvSqrt(len2);
    axis.w = 0.0f;
    t = VuVecDot(&d, &axis) * len2;
    if (height < t) {
        return 0;
    }
    if (t < 0.0f) {
        return 0;
    }
    r += radius;
    VecScale3EvtArea(&d, t * len2);
    VecSubEvtArea(&closest, &axis, &d);
    closest.w = 0.0f;
    r *= r;
    if (r < VuVecDot(&closest, &closest)) {
        return 0;
    }
    return 1;
}
