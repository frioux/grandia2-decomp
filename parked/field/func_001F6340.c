/* score 1965. The switching of bit 4 and the order of saved registers differ. */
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
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[0x26];
    f32 radius;
} Model;

typedef struct Chr {
    u8 pad0[0x24];
    Model *model;
} Chr;

typedef struct Area {
    u8 pad0[5];
    s8 target;
    u8 pad6[6];
    Model *link;
} Area;

typedef struct Item {
    u8 pad0[4];
    s8 kind;
    u8 pad5;
    s16 id;
    u16 state;
    s16 time;
    f32 radius;
    u8 *model;
} Item;

extern s32 D_002397F4;

Chr *func_001CEE38(s32);
s32 func_001E0B60(void);
Area *func_001E1B18(s32);
Item *func_001F3BD0(s16);
void func_001F4318(Vec4 *, f32 *, u8 *);
Model *func_0020DD80(s32);
f32 func_00214760(Vec4 *, Vec4 *);
void *SndAlloc(s32);
void SndPlayAt(void *, s32, u8 *);

/* One frame of the switches the leader can step near. */
void func_001F6340(void) {
    Model *leader = func_001CEE38(0)->model;
    f32 radius = leader->radius;
    f32 *pos = leader->pos;
    s32 off = D_002397F4 & 1;
    s32 i;
    Item *item;

    for (i = 0; (item = func_001F3BD0(i)) != 0; i++) {
        Vec4 d;
        f32 dist, range;

        if (item->kind != 3) {
            continue;
        }
        if (off) {
            item->state &= 0xFFF9;
            continue;
        }
        if (!(item->state & 1)) {
            continue;
        }
        range = radius + item->radius;
        func_001F4318(&d, pos, item->model + 8);
        d.w = 0.0f;
        dist = (*(f32 (**)(f32))0x101994)(func_00214760(&d, &d));
        if (dist < range) {
            if (!(item->state & 2)) {
                if (!(D_002397F4 & 1)) {
                    SndPlayAt(SndAlloc(8), 8, item->model + 8);
                    item->time = 0;
                }
                item->state |= 2;
            }
            item->state |= 4;
            if (!(dist < range * 0.5f) && item->time < 30) {
                if ((s16)item->state & 4) {
                    item->state &= 0xFFFB;
                } else {
                    item->state |= 4;
                }
                item->time++;
            }
        } else if (item->time > 0) {
            if ((s16)item->state & 4) {
                item->state &= 0xFFFB;
            } else {
                item->state |= 4;
            }
            item->time--;
        } else {
            item->state &= 0xFFF9;
        }
        if (range < dist) {
            continue;
        }
        if (item->kind == 3 && (item->state & 1)) {
            s32 n = func_001E0B60();
            s32 k;

            for (k = 0; k < n; k++) {
                Area *a = func_001E1B18(k);
                Model *link;

                if (a->target != 2) {
                    continue;
                }
                link = a->link;
                if (link == 0 || !(link->flags & 0x20)) {
                    continue;
                }
                if (link != func_0020DD80(item->id)) {
                    continue;
                }
                if (func_001CEE38(0)->model->motion > 10) {
                    item->state &= 0xFFFE;
                }
            }
        }
    }
}
