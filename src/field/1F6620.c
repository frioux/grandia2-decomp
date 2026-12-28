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

typedef struct Chr {
    u8 pad0[0x24];
    Model *model;
} Chr;

typedef struct Item {
    u8 pad0[4];
    s8 kind;
    s8 keep;
    s16 flag;
    u16 state;
    u8 padA[2];
    f32 radius;
    u8 *model;
    s16 what;
    s16 second;
    s16 third;
} Item;

typedef struct Pad {
    u8 pad0[0x10];
    s32 pressed;
} Pad;

extern Pad *gFieldPad;
extern s32 D_00239368;
extern s32 D_002471AC;
extern Item *D_002471B0;

s32 func_001F4120(Item *, s32);
s32 func_002074E8(void);
Chr *func_001CEE38(s32);
Item *func_001F3BD0(s16);
void func_001F4318(Vec4 *, f32 *, u8 *);
f32 func_00214760(Vec4 *, Vec4 *);
void SaveCountAdd(s32);
void func_00195828(s16, s16, s16);
void func_001925E8(s32);
void MsgShowNumber(s32);
void MsgRequest(s32, s32);
void SaveFlagWrite(s32, s32);

/* Takes what the leader reaches for, and finishes what was taken. */
void func_001F6620(void) {
    f32 reach;
    Chr *leader;
    Item *item, *found;
    f32 best;
    s32 i;

    if (D_00239368 != 0) {
        s32 done = func_001F4120(D_002471B0, D_002471AC);

        D_002471AC++;
        if (done == 1) {
            D_00239368 = 0;
            D_002471AC = 0;
            switch (D_002471B0->kind) {
            case 0:
                if (D_002471B0->keep != 1) {
                    D_002471B0->state &= 0xFFFE;
                }
                break;
            case 1:
                if (D_002471B0->keep != 1) {
                    D_002471B0->state &= 0xFFFE;
                }
                break;
            }
        }
        return;
    }
    if (!(gFieldPad->pressed & 4)) {
        return;
    }
    if (func_002074E8() == 1) {
        return;
    }
    best = -1.0f;
    leader = func_001CEE38(0);
    found = 0;
    for (i = 0; (item = func_001F3BD0(i)) != 0; i++) {
        Vec4 d;
        f32 radius, dist;

        if ((item->state & 3) != 3) {
            continue;
        }
        if (item->state & 8) {
            continue;
        }
        radius = item->radius;
        reach = 40.0f;
        reach = 40.0f;
        func_001F4318(&d, leader->model->pos, item->model + 8);
        d.w = 0.0f;
        if (90.0f < __builtin_fabsf(d.y + 60.0f)) {
            continue;
        }
        d.y = 0.0f;
        dist = (*(f32 (**)(f32))0x101994)(func_00214760(&d, &d));
        if (dist < radius + reach) {
            if (best < 0.0f) {
                best = dist;
                found = item;
            } else if (dist < best) {
                best = dist;
                found = item;
            }
        }
    }
    if (found != 0) {
        D_002471B0 = found;
        D_00239368 = 1;
        if (!(found->state & 8)) {
            switch (found->kind) {
            case 0:
                if (found->what != 0) {
                    SaveCountAdd(found->what);
                }
                if (found->second != 0) {
                    SaveCountAdd(found->second);
                }
                if (found->third != 0) {
                    SaveCountAdd(found->third);
                }
                func_00195828(found->what, found->second, found->third);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            case 1:
                func_001925E8(found->what);
                MsgShowNumber(found->what);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            default:
                D_00239368 = 0;
                if (found->kind == 2) {
                    MsgRequest(0x3F00, 0);
                }
                break;
            }
        }
    }
}
