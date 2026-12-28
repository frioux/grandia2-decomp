#include "common.h"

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
    u8 pad0[5];
    s8 target;
    s8 shape;
    u8 flags;
    u8 pad8[4];
    Model *link;
    u8 pad10[4];
    f32 pos[3];
    u8 pad20[0xC];
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    f32 radius;
} Area;

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

void func_00214658(Vec4 *);
void func_00214698(s32 *);
void func_002148A8(Vec4 *, Vec4 *);
s32 EvtAreaHitBox(f32 *, f32, Area *);
s32 EvtAreaHitCapsule(f32 *, f32, Area *);
s32 EvtAreaHitCylinder(f32 *, f32, Area *);

/* Says whether a sphere touches an area: first roughly, then by its shape. */
s32 EvtAreaHitTest(f32 *pos, Area *a, f32 r) {
    Vec4 at, ofs;
    f32 *p;
    f32 x, y, z, dx, dy, dz, d, radius;
    f32 scale;
    s32 i;

    x = a->pos[0];
    y = a->pos[1];
    z = a->pos[2];
    if (a->link != 0) {
        x += a->link->pos[0];
        y += a->link->pos[1];
        z += a->link->pos[2];
    }
    if (a->flags & 4) {
        p = (f32 *)a->rot;
        at.x = x;
        at.y = y;
        at.z = z;
        ofs.x = a->ofs[0];
        ofs.y = a->ofs[1];
        ofs.z = a->ofs[2];
        ofs.w = 1.0f;
        (*(s32 (**)(void))0x10087C)();
        (*(void (**)(s32))0x100A98)(0);
        func_00214658(&at);
        func_00214698((s32 *)p);
        func_002148A8(&ofs, &ofs);
        (*(void (**)(void))0x10080C)();
        x = ofs.x;
        y = ofs.y;
        z = ofs.z;
    }
    dx = pos[0] - x;
    dy = pos[1] - y;
    dz = pos[2] - z;
    d = SQRT(dx * dx + dy * dy + dz * dz);
    radius = a->radius;
    if (a->flags & 8) {
{
        p = a->scale;
        scale = 0.0f;
        for (i = 0; i < 3; i++) {
            f32 v = *p++;

            if (scale < v) {
                scale = v;
            }
        }
}
        radius *= scale;
    }
    if (d < r + radius) {
        switch (a->shape) {
        case 0:
            return EvtAreaHitBox(pos, r, a);
        case 1:
            return EvtAreaHitCapsule(pos, r, a);
        case 2:
            return EvtAreaHitCylinder(pos, r, a);
        case 3:
            return 1;
        }
        return 1;
    }
    return 0;
}
