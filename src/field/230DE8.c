#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
} S249914;
typedef struct {
    u8 pad0[0x24];
    f32 *position;
} S2498A4;
typedef struct {
    s32 unk0;
    f32 x;
    f32 y;
} S249920;
extern S2498A4 *gLaneGameRunner;
extern s16 D_00249910;
extern s16 gLaneGameHazardState;
extern s16 gLaneGameHazardDelay;
extern S249914 *gLaneGameHazard;
extern f32 gLaneGameHazardVelocity[3];
extern s16 gLaneGameRunnerDelay;
extern s16 gLaneGameLevel;
extern s16 gLaneGameDropWaits[];
extern f32 RandScaleMiniGameDraw(f32);
extern f32 RandSpreadMiniGameDraw(f32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void LaneGameHazardUpdate(void) {
    S249914 *obj;
    f32 *p;
    f32 range;
    f32 dx;
    f32 dy;
    f32 dz;
    if (gLaneGameLevel == 0) {
        return;
    }
    switch (gLaneGameHazardState) {
    case 0:
        if (gLaneGameHazardDelay > 0) {
            gLaneGameHazardDelay--;
            break;
        }
        range = RandScaleMiniGameDraw(3.0f);
        gLaneGameHazard->y = 300.0f;
        gLaneGameHazard->x = 4360.0f;
        if (range < 1.0f) {
            gLaneGameHazard->z = 1000.0f;
        } else if (range < 2.0f) {
            gLaneGameHazard->z = 650.0f;
        } else {
            gLaneGameHazard->z = 300.0f;
        }
        gLaneGameHazardVelocity[0] = 0.0f;
        gLaneGameHazardState = 1;
        gLaneGameHazardVelocity[1] = -28.0f;
        gLaneGameHazard->flags &= ~8;
        gLaneGameHazardVelocity[2] = 0.0f;
        break;
    case 1:
        gLaneGameHazardVelocity[1] += -4.0f;
        obj = gLaneGameHazard;
        p = gLaneGameRunner->position;
        obj->x += gLaneGameHazardVelocity[0];
        obj->y += gLaneGameHazardVelocity[1];
        obj->z += gLaneGameHazardVelocity[2];
        dz = obj->z - p[4];
        dx = obj->x - p[2];
        dy = obj->y - p[3];
        if ((njSqrt((dx * dx) + (dz * dz)) < 20.0f) && (__builtin_fabsf(dy) < 40.0f)) {
            gLaneGameRunnerDelay = 150;
            gLaneGameHazardState = 2;
            SndPlay(SndAlloc(0xDB7), 0xDB7);
        }
        if (gLaneGameHazard->y < (-100.0f)) {
            gLaneGameHazardState = 3;
        }
        break;
    case 2:
        if (gLaneGameRunnerDelay > 0) {
            gLaneGameRunnerDelay--;
            gLaneGameHazard->x = gLaneGameRunner->position[2];
            gLaneGameHazard->y = gLaneGameRunner->position[3];
            gLaneGameHazard->z = gLaneGameRunner->position[4];
            break;
        }
        gLaneGameHazardVelocity[0] = RandScaleMiniGameDraw(15.0f);
        gLaneGameHazardVelocity[1] = 0.0f;
        gLaneGameHazardVelocity[2] = RandSpreadMiniGameDraw(15.0f);
        gLaneGameHazardState = 3;
        break;
    case 3:
        gLaneGameHazardVelocity[1] += -4.0f;

        gLaneGameHazard->x += gLaneGameHazardVelocity[0];
        gLaneGameHazard->y += gLaneGameHazardVelocity[1];
        gLaneGameHazard->z += gLaneGameHazardVelocity[2];
        if (gLaneGameHazard->y < (-500.0f)) {
            gLaneGameHazard->flags |= 8;
            gLaneGameHazardState = 0;
            gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(30.0f);
        }
        break;
    }
}
