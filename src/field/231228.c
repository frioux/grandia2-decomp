#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} S231228Model;
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    S231228Model *model;
} S231228Actor;
typedef struct {
    s32 unk0;
    u32 flags;
} S231228Effect;
typedef struct {
    s32 unk0;
    f32 x;
    f32 y;
    s32 unkC;
    s16 unk10;
} S231228Slot;
extern s16 gLaneGameResult;
extern s16 gLaneGameSecondFrames;
extern s16 gLaneGameSecondsLeft;
extern s16 gLaneGameScore;
extern Vec gLaneGameSavedPosition;
extern s32 gLaneGameSavedAngle;
extern s16 gLaneGameStepCount;
extern S231228Actor *gLaneGameRunner;
extern s16 gLaneGameRunnerAction;
extern s16 gLaneGameLane;
extern s16 gLaneGameCatchPressTimer;
extern s16 gLaneGameCatchPause;
extern s16 gLaneGameRunnerDelay;
extern S231228Slot gLaneGameTargets[3];
extern S231228Effect *gLaneGameTargetModels[3];
extern S231228Effect *gLaneGameItemModels[3];
extern S231228Effect *gLaneGameHazard;
extern s16 gLaneGameHazardState;
extern s16 gLaneGameHazardDelay;
extern s16 gLaneGameLevel;
extern s16 gLaneGameDropWaits[];
extern S231228Actor *PartyGetMemberById(s32);
extern void ChrObjSetMotionNumberMiniGameDraw(S231228Model *, s32);
extern void ChrObjSetMotionFrameMiniGameDraw(S231228Model *, f32);
extern S231228Effect *FldObjFindById(s32);
extern S231228Effect *ChrModelFindPart(S231228Effect *, s32);
extern void LaneGameTargetsUpdate(void);
extern f32 RandScaleMiniGameDraw(f32);

void LaneGameSetup(void) {
    S231228Effect *effect;
    s32 i;

    gLaneGameResult = -1;
    gLaneGameSecondsLeft = 30;
    gLaneGameSecondFrames = 30;
    gLaneGameScore = 0;
    gLaneGameRunner = PartyGetMemberById(1);
    gLaneGameRunner->flags |= 0x40;
    gLaneGameSavedPosition.x = gLaneGameRunner->model->x;
    gLaneGameSavedPosition.y = gLaneGameRunner->model->y;
    gLaneGameSavedPosition.z = gLaneGameRunner->model->z;
    gLaneGameSavedAngle = gLaneGameRunner->angle;
    gLaneGameRunnerAction = 1;
    gLaneGameLane = 1;
    gLaneGameRunner->model->x = 4200.0f;
    gLaneGameRunner->model->y = 0.0f;
    gLaneGameRunner->model->z = 650.0f;
    gLaneGameRunner->angle = -0x4000;
    ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->model, 1);
    ChrObjSetMotionFrameMiniGameDraw(gLaneGameRunner->model, 0.0f);
    gLaneGameCatchPressTimer = 0;
    gLaneGameCatchPause = 0;
    gLaneGameRunnerDelay = 0;
    gLaneGameStepCount = 0;
    effect = FldObjFindById(1);
    gLaneGameTargetModels[0] = ChrModelFindPart(effect, 1);
    gLaneGameTargetModels[1] = ChrModelFindPart(effect, 2);
    gLaneGameTargetModels[2] = ChrModelFindPart(effect, 3);
    gLaneGameItemModels[0] = ChrModelFindPart(effect, 4);
    gLaneGameItemModels[1] = ChrModelFindPart(effect, 5);
    gLaneGameItemModels[2] = ChrModelFindPart(effect, 6);
    gLaneGameTargetModels[0]->flags &= ~1;
    gLaneGameTargetModels[1]->flags &= ~1;
    gLaneGameTargetModels[2]->flags &= ~1;
    gLaneGameItemModels[0]->flags &= ~8;
    gLaneGameItemModels[1]->flags &= ~8;
    gLaneGameItemModels[2]->flags &= ~8;
    for (i = 0; i < 3; i++) {
        gLaneGameTargets[i].unk0 = 1;
        gLaneGameTargets[i].x = gLaneGameTargets[i].y = -700.0f;
        gLaneGameTargets[i].unkC = 0;
        gLaneGameTargets[i].unk10 = 0;
    }
    LaneGameTargetsUpdate();
    gLaneGameHazard = FldObjFindById(2);
    gLaneGameHazard->flags |= 8;
    gLaneGameHazardState = 0;
    gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(60.0f);
}
