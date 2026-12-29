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

/* bits of Item.state */
#define SWITCH_ON 1
#define SWITCH_NEAR 2 /* the leader is on it */
#define SWITCH_BLINK 4 /* turned over every frame while time counts */

#define SWITCH_KIND 3

/* One frame of the switches the leader can step near. */
void FldTreasureSwitchTick(void) {
    Model *leader;
    f32 radius;
    f32 *pos;
    s32 lock;
    s32 i;
    Item *item;
    s16 state;
    s32 was;

    leader = PartyMemberGet(0)->model;
    radius = leader->radius;
    pos = leader->pos;
    lock = gFieldInputLock;
    for (i = 0; (item = FldTreasureGet(i)) != 0; i++) {
        Vec4 d;
        f32 dist, range;
        u8 *to;

        if (item->kind != SWITCH_KIND) {
            continue;
        }
        if (lock & 1) {
            item->state &= 0xFFFF & ~(SWITCH_NEAR | SWITCH_BLINK);
            continue;
        }
        if (!(item->state & SWITCH_ON)) {
            continue;
        }
        to = item->model + 8;
        range = radius + item->radius;
        VecSubDirMoveCmd(&d, pos, to);
        d.w = 0.0f;
        dist = sqrtf(VuVecDot(&d, &d));
        if (dist < range) {
            if (!(item->state & SWITCH_NEAR)) {
                if (!(gFieldInputLock & 1)) {
                    SndPlayAt(SndAlloc(8), 8, item->model + 8);
                    item->time = 0;
                }
                item->state |= SWITCH_NEAR;
            }
            state = item->state;
            item->state |= SWITCH_BLINK;
            do { /* matching quirk */
                was = state;
            } while (0);
            if (!(dist < range * 0.5f) && item->time < 30) {
                if (was & SWITCH_BLINK) {
                    item->state = was & (0xFFFF & ~SWITCH_BLINK);
                } else {
                    item->state = was | SWITCH_BLINK;
                }
                item->time++;
            }
        } else {
            state = item->state;
            if (item->time > 0) {
                if (state & SWITCH_BLINK) {
                    item->state = state & (0xFFFF & ~SWITCH_BLINK);
                } else {
                    item->state = state | SWITCH_BLINK;
                }
                item->time--;
            } else {
                item->state &= 0xFFFF & ~(SWITCH_NEAR | SWITCH_BLINK);
            }
        }
        if (range < dist) {
            continue;
        }
        /* matching quirk: the loop raises the weight of k */
        do {
        if (item->kind == SWITCH_KIND && (item->state & SWITCH_ON)) {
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
                    item->state &= 0xFFFF & ~SWITCH_ON;
                }
            }
        }
        } while (0);
    }
}
