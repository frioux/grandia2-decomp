/* score 5433 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 flags;
    f32 x;
    f32 target;
    f32 speed;
    s16 wait;
} S2498B8;
typedef struct  {
    u8 pad0[0x10];
    f32 x;
} S2498F8;
typedef struct  {
    s32 unk0;
    u32 flags;
} S249908;
typedef struct  {
    f32 speed;
    f32 range;
    f32 wait;
    f32 waitRange;
} S23B970;
extern S2498B8 D_002498B8[3];
extern S2498F8 *D_002498F8[3];
extern S249908 *D_00249908[3];
extern s16 gLaneGameLevel;
extern f32 D_0023B8F0[][4];
extern S23B970 D_0023B970[];
extern f32 RandSpreadMiniGameDraw(f32);
extern f32 RandScaleMiniGameDraw();
extern void *FldPointLightFindById(s32);
extern void LightSetPositionMiniGameDraw(void *, f32 *);
extern void LightOnMiniGameDraw(void *);
extern void LightOffMiniGameDraw(void *);

void LaneGameTargetsUpdate(void) {
    S23B970 *range;
    S2498B8 *slot;
    s32 i;
    f32 v[3];
    void *p;
    s32 temp_new;
    do {
    }
    while (0);
    range = D_0023B970;
    range += (gLaneGameLevel < 3) ? (0) : ((gLaneGameLevel >= 6) ? (1) : (2));
    temp_new = range->wait;
    for (i = 0; i < 3; i++) {
        slot = D_002498B8;
        slot += i;
        if (slot->x < slot->target) {
            do {
                slot->x += slot->speed;
            }
            while (0);
            if (slot->target < slot->x) {
                slot->x = slot->target;
            }
        } else
            if (slot->target < slot->x) {
            slot->x -= slot->speed;
            do {
            }
            while (0);
            if (slot->x < slot->target) {
                do {
                }
                while (0);
                slot->x = slot->target;
            }
        } else
            if (slot->wait > 0) {
            slot->wait--;
        } else {
            if (slot->x == (-700.0f)) {
                slot->flags |= 1;
                D_00249908[i]->flags &= ~8;
                slot->target = 0.0f - RandSpreadMiniGameDraw(120.0f);
                slot->speed = D_0023B8F0[gLaneGameLevel][2] + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel][3]);
                slot->wait = temp_new + RandScaleMiniGameDraw(range->waitRange);
            } else
                if (slot->flags & 1) {
                slot->target = 0.0f - RandSpreadMiniGameDraw(120.0f);
                slot->speed = D_0023B8F0[gLaneGameLevel][0] + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel][1], 0);
                slot->wait = range->speed + RandScaleMiniGameDraw(range->range);
            } else {
                slot->target = -700.0f;
                slot->speed = D_0023B8F0[gLaneGameLevel][2] + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel][3]);
                slot->wait = temp_new + RandScaleMiniGameDraw(range->waitRange);
            }
        }
        D_002498F8[i]->x = slot->x + (-1050.0f);
    }
    for (i = 0; i < 3; i++) {
        p = FldPointLightFindById(i + 4);
        if (p == 0) {
            break;
        }
        slot = &D_002498B8[i];
        v[0] = 4500.0f;
        v[1] = slot->x + 130.0f;
        v[2] = 1000.0f - (i * 350.0f);
        LightSetPositionMiniGameDraw(p, v);
        if (slot->flags & 1) {
            LightOnMiniGameDraw(p);
        } else {
            LightOffMiniGameDraw(p);
        }
    }
}
