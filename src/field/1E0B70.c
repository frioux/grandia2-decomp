#include "common.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x23];
    u8 pressed;
} Model;

typedef struct Member {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    Model *model;
} Member;

typedef struct Foe {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[0xA0];
    f32 radius;
} Foe;

typedef struct Prop {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x40];
    f32 offset[3];
} Prop;

typedef struct Area {
    u8 pad0[4];
    s8 state;
    s8 target;
    u8 pad6;
    u8 flags;
    s8 mode;
    u8 check;
    u8 padA;
    u8 result;
    u8 padC[4];
    s16 start;
    s16 count;
    u8 pad14[0x5C];
} Area;

typedef struct Areas {
    s32 count;
    Area *areas;
} Areas;

typedef struct Pad {
    u8 pad0[0x10];
    s32 repeat;
} Pad;

extern Areas *D_00238EF8;
extern s32 D_00238EFC;
extern s32 D_00238F00;
extern s32 D_00238F04;
extern s32 D_00239888;
extern s32 D_0023988C;
extern s32 D_002397F4;
extern Pad *gFieldPad;

void func_001CEDF8(s32);
Member *func_001CEE38(s32);
Foe *func_001D51C8(s32);
Prop *func_0020DD80(s32);
Member *func_0020D248(s32);
f32 *func_001CCAD0(void);
s32 EvtAreaHitTest(f32 *, Area *, f32);

/* Finds who stands in each of the map's event areas and what that sets off. */
void EvtAreaUpdate(void) {
    f32 at[3];
    s32 n;
    s32 i;
    s32 j;
    s32 pushed;
    s32 hit;
    s32 diff;
    s32 old;
    s32 on;
    s32 off;
    Area *a;
    Member *m;
    Foe *e;
    Prop *q;

    if (D_00238EFC == 0) {
        return;
    }
    pushed = 0;
    n = D_00238EF8->count;
    D_00239888 = 0;
    D_00238F00 = 0;
    D_00238F04 = 0;
    func_001CEDF8(3);
    if (!(D_002397F4 & 1)) {
        pushed = gFieldPad->repeat & 4;
    }
    for (i = 0; i < n; i++) {
        a = &D_00238EF8->areas[i];
        if (!(a->flags & 1)) {
            a->result = 0;
            continue;
        }
        if ((a->result & 1) && (a->flags & 2)) {
            a->result = 0;
            a->flags &= 0xFE;
            continue;
        }
        a->result = 0;
        switch (a->target) {
        case 0:
        case 3:
            if (a->mode == 0 && pushed == 0) {
                a->result = 0;
                continue;
            }
            hit = 0;
            if (a->check & 1) {
                for (j = 0; j < 4; j++) {
                    m = func_001CEE38(j);
                    if (m == 0) {
                        break;
                    }
                    if ((m->flags & 1) && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                        hit |= 1 << j;
                    }
                }
            }
            if (a->check & 2) {
                for (j = 0; (e = func_001D51C8(j)) != 0; j++) {
                    if ((e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->check & 4) {
                for (j = 0; (e = func_001D51C8(j)) != 0; j++) {
                    if (!(e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->check & 8) {
                for (j = a->start; j < a->start + a->count; j++) {
                    q = func_0020DD80(j);
                    if (q == 0) {
                        break;
                    }
                    at[0] = q->pos[0] + q->offset[0];
                    at[1] = q->pos[1] + q->offset[1];
                    at[2] = q->pos[2] + q->offset[2];
                    if (EvtAreaHitTest(at, a, 0.0f)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            old = a->state;
            a->state = hit;
            diff = hit ^ old;
            off = old & diff;
            on = hit & diff;
            switch (a->mode) {
            case 0:
                if (hit & 1) {
                    a->result |= 1;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 1:
                if (on & 1) {
                    a->result |= 3;
                } else {
                    a->result |= 2;
                }
                a->result |= (on & 0xF) << 4;
                break;
            case 2:
                if (off & 1) {
                    a->result |= 5;
                } else {
                    a->result |= 4;
                }
                a->result |= (off & 0xF) << 4;
                break;
            case 3:
                if (hit) {
                    a->result |= 7;
                } else {
                    a->result |= 6;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 4:
                if (hit & 1) {
                    a->result |= 9;
                } else {
                    a->result |= 8;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            }
            if (a->target == 3 && (a->result & 0x11) == 0x11 && a->start >= D_00239888) {
                D_00239888 = a->start;
                D_0023988C = a->count;
            }
            break;
        case 1:
            if (EvtAreaHitTest(func_001CCAD0(), a, 40.0f)) {
                func_001CEDF8(2);
            }
            break;
        case 4:
            for (j = 1; j < 10; j++) {
                m = func_0020D248(j);
                if (m != 0 && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                    D_00238F00 |= 1 << j;
                    if (m->model->pressed < 4) {
                        m->model->pressed++;
                    }
                }
            }
            for (j = 0; (e = func_001D51C8(j)) != 0; j++) {
                if (EvtAreaHitTest(e->model->pos, a, e->radius)) {
                    D_00238F04 |= 1 << j;
                    if (e->model->pressed < 4) {
                        e->model->pressed++;
                    }
                }
            }
            break;
        }
    }
    for (j = 1; j < 10; j++) {
        m = func_0020D248(j);
        if (m != 0 && !((D_00238F00 >> j) & 1) && m->model->pressed != 0) {
            m->model->pressed--;
        }
    }
    for (j = 0; (e = func_001D51C8(j)) != 0; j++) {
        if (!((D_00238F04 >> j) & 1) && e->model->pressed != 0) {
            e->model->pressed--;
        }
    }
}
