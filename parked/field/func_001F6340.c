/* score 1545. The two tests of kind 3 load the constant each time on the disc (three: a stand-in);
 * k and i + 1 swap registers. */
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

extern s32 gFieldInputLock;

Chr *PartyMemberGet(s32);
s32 EvtAreaGetCount(void);
Area *EvtAreaGet(s32);
Item *FldTreasureGet(s16);
void VecSubDirMoveCmd(Vec4 *, f32 *, u8 *);
Model *FldObjGet(s32);
f32 VuVecDot(Vec4 *, Vec4 *);
void *SndAlloc(s32);
void SndPlayAt(void *, s32, u8 *);

/* One frame of the switches the leader can step near. */
void FldTreasureSwitchTick(void) {
    Model *leader = PartyMemberGet(0)->model;
    f32 radius = leader->radius;
    f32 *pos = leader->pos;
    s32 off = gFieldInputLock & 1;
    s32 i;
    s32 three;
    s32 flags;
    Item *item;

    for (i = 0; (item = FldTreasureGet(i)) != 0; i++) {
        Vec4 d;
        f32 dist, range;

        if (item->kind != (three = 3)) {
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
        VecSubDirMoveCmd(&d, pos, item->model + 8);
        d.w = 0.0f;
        dist = sqrtf(VuVecDot(&d, &d));
        if (dist < range) {
            if (!(item->state & 2)) {
                if (!(gFieldInputLock & 1)) {
                    SndPlayAt(SndAlloc(8), 8, item->model + 8);
                    item->time = 0;
                }
                item->state |= 2;
            }
            flags = (s16)item->state;
            item->state = flags | 4;
            if (!(dist < range * 0.5f) && item->time < 30) {
                if (flags & 4) {
                    item->state = (u16)flags & 0xFFFB;
                } else {
                    item->state = flags | 4;
                }
                item->time++;
            }
        } else {
            flags = (s16)item->state;
            if (item->time > 0) {
                if (flags & 4) {
                    item->state = (u16)flags & 0xFFFB;
                } else {
                    item->state = flags | 4;
                }
                item->time--;
            } else {
                item->state &= 0xFFF9;
            }
        }
        if (range < dist) {
            continue;
        }
        three = 3; if (item->kind == three && (item->state & 1)) {
            s32 n = EvtAreaGetCount();
            s32 k;

            for (k = 0; k < n; k++) {
                Area *a = EvtAreaGet(k);
                Model *link;

                if (a->target != 2) {
                    continue;
                }
                link = a->link;
                if (link == 0 || !(link->flags & 0x20)) {
                    continue;
                }
                if (link != FldObjGet(item->id)) {
                    continue;
                }
                if (PartyMemberGet(0)->model->motion > 10) {
                    item->state &= 0xFFFE;
                }
            }
        }
    }
}
