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
extern s32 gFldTreasureTaking;
extern s32 gFldTreasureTakeFrame;
extern Item *gFldTreasureTaken;

s32 FldTreasureTakeStep(Item *, s32);
s32 MsgBlocksPlay(void);
Chr *PartyMemberGet(s32);
Item *FldTreasureGet(s16);
void VecSubDirMoveCmd(Vec4 *, f32 *, u8 *);
f32 VuVecDot(Vec4 *, Vec4 *);
void SaveCountAdd(s32);
void MsgItemChoice(s16, s16, s16);
void SaveGoldAdd(s32);
void MsgShowNumber(s32);
void MsgRequest(s32, s32);
void SaveFlagWrite(s32, s32);

/* Takes what the leader reaches for, and finishes what was taken. */
void FldTreasureTakeUpdate(void) {
    f32 reach;
    Chr *leader;
    Item *item, *found;
    f32 best;
    s32 i;

    if (gFldTreasureTaking != 0) {
        s32 done = FldTreasureTakeStep(gFldTreasureTaken, gFldTreasureTakeFrame);

        gFldTreasureTakeFrame++;
        if (done == 1) {
            gFldTreasureTaking = 0;
            gFldTreasureTakeFrame = 0;
            switch (gFldTreasureTaken->kind) {
            case 0:
                if (gFldTreasureTaken->keep != 1) {
                    gFldTreasureTaken->state &= 0xFFFE;
                }
                break;
            case 1:
                if (gFldTreasureTaken->keep != 1) {
                    gFldTreasureTaken->state &= 0xFFFE;
                }
                break;
            }
        }
        return;
    }
    if (!(gFieldPad->pressed & 4)) {
        return;
    }
    if (MsgBlocksPlay() == 1) {
        return;
    }
    best = -1.0f;
    leader = PartyMemberGet(0);
    found = 0;
    for (i = 0; (item = FldTreasureGet(i)) != 0; i++) {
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
        VecSubDirMoveCmd(&d, leader->model->pos, item->model + 8);
        d.w = 0.0f;
        if (90.0f < __builtin_fabsf(d.y + 60.0f)) {
            continue;
        }
        d.y = 0.0f;
        dist = sqrtf(VuVecDot(&d, &d));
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
        gFldTreasureTaken = found;
        gFldTreasureTaking = 1;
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
                MsgItemChoice(found->what, found->second, found->third);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            case 1:
                SaveGoldAdd(found->what);
                MsgShowNumber(found->what);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            default:
                gFldTreasureTaking = 0;
                if (found->kind == 2) {
                    MsgRequest(0x3F00, 0);
                }
                break;
            }
        }
    }
}
