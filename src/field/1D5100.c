#include "common.h"

typedef struct {
    u8 pad0[0x14];
    f32 cx, cy, cz;
} Area1D5100;

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1D5100;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model1D5100 *model;
    u8 pad10[0x44 - 0x10];
    s8 area;
    u8 pad45[0xA0 - 0x45];
    Area1D5100 *areas[4];
} Obj1D5100;

void ChrTenantSetArea(Obj1D5100 *a, s32 idx) {
    Area1D5100 *m;
    Model1D5100 *p;
    if (idx == 0xFF) {
        a->flags &= 0xEFFF;
        return;
    }
    if ((u32)idx >= 4) {
        a->flags &= 0xEFFF;
        return;
    }
    a->area = idx;
    p = a->model;
    m = a->areas[idx];
    p->pos[0] = m->cx;
    a->flags |= 0x1000;
    p->pos[1] = m->cy;
    p->pos[2] = m->cz;
}
