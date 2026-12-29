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

extern S2498B8 D_002498B8[3];
extern S2498F8 *D_002498F8[3];
extern S249908 *D_00249908[3];
extern s16 gLaneGameLevel;
extern S23B970 D_0023B8F0[];
extern S23B970 D_0023B970[];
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
        if (D_002498B8[i].x < D_002498B8[i].target) {
            D_002498B8[i].x += D_002498B8[i].speed;
            if (D_002498B8[i].x > D_002498B8[i].target) {
                D_002498B8[i].x = D_002498B8[i].target;
            }
        } else if (D_002498B8[i].x > D_002498B8[i].target) {
            D_002498B8[i].x -= D_002498B8[i].speed;
            if (D_002498B8[i].x < D_002498B8[i].target) {
                D_002498B8[i].x = D_002498B8[i].target;
            }
        } else if (D_002498B8[i].wait > 0) {
            D_002498B8[i].wait--;
        } else if (D_002498B8[i].x == -700.0f) {
            D_002498B8[i].flags |= 1;
            D_00249908[i]->flags &= ~8;
            D_002498B8[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            D_002498B8[i].speed =
                D_0023B8F0[gLaneGameLevel].back + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel].backRange);
            D_002498B8[i].wait = D_0023B970[rank].back + RandScaleMiniGameDraw(D_0023B970[rank].backRange);
        } else if (D_002498B8[i].flags & 1) {
            D_002498B8[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            D_002498B8[i].speed = D_0023B8F0[gLaneGameLevel].out + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel].outRange);
            D_002498B8[i].wait = D_0023B970[rank].out + RandScaleMiniGameDraw(D_0023B970[rank].outRange);
        } else {
            D_002498B8[i].target = -700.0f;
            D_002498B8[i].speed =
                D_0023B8F0[gLaneGameLevel].back + RandScaleMiniGameDraw(D_0023B8F0[gLaneGameLevel].backRange);
            D_002498B8[i].wait = D_0023B970[rank].back + RandScaleMiniGameDraw(D_0023B970[rank].backRange);
        }
        D_002498F8[i]->x = D_002498B8[i].x + -1050.0f;
    }
    for (i = 0; i < 3 && (p = FldPointLightFindById(i + 4)) != NULL; i++) {
        v[0] = 4500.0f;
        v[1] = D_002498B8[i].x + 130.0f;
        v[2] = 1000.0f - i * 350.0f;
        LightSetPositionMiniGameDraw(p, v);
        if (D_002498B8[i].flags & 1) {
            LightOnMiniGameDraw(p);
        } else {
            LightOffMiniGameDraw(p);
        }
    }
}
