#include "common.h"

typedef struct {
    s32 flags;
    f32 x;
    f32 target;
    f32 speed;
    s16 wait;
} S2498B8;

typedef struct {
    u8 pad0[0x10];
    f32 x;
} S2498F8;

typedef struct {
    s32 unk0;
    u32 flags;
} S249908;

typedef struct {
    f32 out;
    f32 outRange;
    f32 back;
    f32 backRange;
} S23B970;

extern S2498B8 gLaneGameTargets[3];
extern S2498F8 *gLaneGameTargetModels[3];
extern S249908 *gLaneGameItemModels[3];
extern s16 gLaneGameLevel;
extern S23B970 gLaneGameTargetSpeeds[];
extern S23B970 gLaneGameTargetWaits[];
extern f32 RandSpreadMiniGameDraw(f32);
extern f32 RandScaleMiniGameDraw(f32);
extern void *FldPointLightFindById(s32);
extern void LightSetPositionMiniGameDraw(void *, f32 *);
extern void LightOnMiniGameDraw(void *);
extern void LightOffMiniGameDraw(void *);

void LaneGameTargetsUpdate(void) {
    f32 v[3];
    void *p;
    s32 i;
    s32 rank;

    if (gLaneGameLevel < 3) {
        rank = 0;
    } else if (gLaneGameLevel < 6) {
        rank = 1;
    } else {
        rank = 2;
    }
    for (i = 0; i < 3; i++) {
        if (gLaneGameTargets[i].x < gLaneGameTargets[i].target) {
            gLaneGameTargets[i].x += gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].x > gLaneGameTargets[i].target) {
                gLaneGameTargets[i].x = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].x > gLaneGameTargets[i].target) {
            gLaneGameTargets[i].x -= gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].x < gLaneGameTargets[i].target) {
                gLaneGameTargets[i].x = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].wait > 0) {
            gLaneGameTargets[i].wait--;
        } else if (gLaneGameTargets[i].x == -700.0f) {
            gLaneGameTargets[i].flags |= 1;
            gLaneGameItemModels[i]->flags &= ~8;
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        } else if (gLaneGameTargets[i].flags & 1) {
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed = gLaneGameTargetSpeeds[gLaneGameLevel].out + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].outRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].out + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].outRange);
        } else {
            gLaneGameTargets[i].target = -700.0f;
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        }
        gLaneGameTargetModels[i]->x = gLaneGameTargets[i].x + -1050.0f;
    }
    for (i = 0; i < 3 && (p = FldPointLightFindById(i + 4)) != NULL; i++) {
        v[0] = 4500.0f;
        v[1] = gLaneGameTargets[i].x + 130.0f;
        v[2] = 1000.0f - i * 350.0f;
        LightSetPositionMiniGameDraw(p, v);
        if (gLaneGameTargets[i].flags & 1) {
            LightOnMiniGameDraw(p);
        } else {
            LightOffMiniGameDraw(p);
        }
    }
}
