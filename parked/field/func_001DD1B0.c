/* score 50. */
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

typedef struct AreaList {
    s32 count;
    Area *items[1];
} AreaList;

extern AreaList *D_00238EF0;

#define SQRT(x) (*(f32 (**)(f32))0x101994)(x)

s32 EvtAreaGetCount(void);
Area *EvtAreaGet(s32);
void func_00214448(Vec4 *);
void func_002144A8(s32, s32, s32);
void func_002148A8(Vec4 *, Vec4 *);

/* Lists the solid areas near a sphere. */
void func_001DD1B0(f32 *pos, f32 r) {
    Vec4 at, ofs;
    f32 x, y, z, dx, dy, dz, d, radius;
    f32 scale;
    s32 i;
    s32 k;
    s32 n;

    n = EvtAreaGetCount();
    (*(void (**)(void))0x10087C)();
    for (i = 0; i < n; i++) {
        Area *a = EvtAreaGet(i);

        if (a->target == 2 && (a->flags & 1)) {
            x = a->pos[0];
            y = a->pos[1];
            z = a->pos[2];
            if (a->link != 0) {
                x += a->link->pos[0];
                y += a->link->pos[1];
                z += a->link->pos[2];
            }
            if (a->flags & 4) {
                at.x = x;
                at.y = y;
                at.z = z;
                {
                    f32 *from;

                    ofs.x = (from = a->ofs)[0];
                    ofs.y = a->ofs[1];
                    ofs.z = a->ofs[2];
                }
                ofs.w = 1.0f;
                (*(void (**)(s32))0x100A98)(0);
                func_00214448(&at);
                func_002144A8(a->rot[0], a->rot[1], a->rot[2]);
                func_002148A8(&ofs, &ofs);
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
                f32 *p = a->scale;
                scale = 0.0f;
                for (k = 0; k < 3; k++) {
                    f32 v = *p++;

                    if (scale < v) {
                        scale = v;
                    }
                }
}
                radius *= scale;
            }
            if (d < r + radius) {
                AreaList *l = D_00238EF0;
                s32 c = l->count;

                k = c;
                l->count = k + 1;
                l->items[k] = a;
            }
        }
    }
    (*(void (**)(void))0x10080C)();
    NO_TAIL_CALL();
}
