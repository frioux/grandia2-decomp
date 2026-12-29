#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} S22DA78Model;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    S22DA78Model *model;
} S22DA78Actor;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    S22DA78Model *model;
    u8 pad10[0x14];
    s32 angle;
} S22DA78Object;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    s32 unk10;
    f32 unk14;
} S249860;

extern s16 gMiniGameResult;
extern f32 gMiniGameSavedPositions[2][3];
extern s32 gMiniGameSavedAngles[2];
extern s16 gMiniGameRound;
extern s16 gMiniGameWins[2];
extern S249860 gMiniGamePullers[2];
extern S249860 *gMiniGamePlayer;
extern S249860 *gMiniGameRival;
extern S22DA78Actor *gMiniGamePlayerActor;
extern S22DA78Object *gMiniGameRivalActor;
extern S22DA78Actor *gMiniGameBystander;
extern s16 gMiniGameRivalPhase;
extern s16 gMiniGameRivalPhaseTimer;
extern s16 gMiniGameLevel;
extern f32 gMiniGamePlayerDrainByLevel[];
extern f32 gMiniGameRivalDrainByLevel[];
extern void FieldMapKeptTablesLoad(s32);
extern S22DA78Actor *PartyGetMemberById(s32);
extern S22DA78Object *ChrTenantFindById(s32);
extern S22DA78Actor *PartyMemberGet(s32);
extern void ChrObjSetMotionNumberMiniGame(S22DA78Model *, s32);
extern void ChrObjSetFlagsMiniGame(S22DA78Model *, s32, s32);
extern void ChrObjSetMotionFrameMiniGame(S22DA78Model *, f32);

void MiniGameSetup(void) {
    S22DA78Actor *actor;
    s32 i;

    gMiniGamePlayer = &gMiniGamePullers[0];
    gMiniGameRival = &gMiniGamePullers[1];
    gMiniGameResult = -1;
    gMiniGameRound = 0;
    gMiniGameWins[1] = gMiniGameWins[0] = 0;
    gMiniGamePlayer->z = gMiniGamePlayerDrainByLevel[gMiniGameLevel];
    gMiniGameRival->z = gMiniGameRivalDrainByLevel[gMiniGameLevel];
    gMiniGameRivalPhase = 2;
    gMiniGameRivalPhaseTimer = 30;
    FieldMapKeptTablesLoad(1);

    gMiniGamePlayerActor = PartyGetMemberById(1);
    gMiniGamePlayerActor->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x81);
    ChrObjSetFlagsMiniGame(gMiniGamePlayerActor->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(gMiniGamePlayerActor->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->model, 0.0f);
    gMiniGameBystander = PartyGetMemberById(2);
    gMiniGameRivalActor = ChrTenantFindById(0x65);
    gMiniGameRivalActor->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->model, 0x81);
    ChrObjSetFlagsMiniGame(gMiniGameRivalActor->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(gMiniGameRivalActor->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->model, 0.0f);
    for (i = 0; i < 3; i++) {
        gMiniGameSavedPositions[0][i] = gMiniGamePlayerActor->model->pos[i];
        gMiniGameSavedPositions[1][i] = gMiniGameRivalActor->model->pos[i];
    }
    gMiniGameSavedAngles[0] = gMiniGamePlayerActor->angle;
    gMiniGameSavedAngles[1] = gMiniGameRivalActor->angle;
    if (gMiniGameLevel != 0) {
        for (i = 1; i < 4; i++) {
            actor = PartyMemberGet(i);
            if (actor != NULL) {
                actor->flags ^= 1;
            }
        }
    }
    gMiniGamePlayerActor->model->pos[0] = 0.0f;
    gMiniGamePlayerActor->model->pos[1] = 0.0f;
    gMiniGamePlayerActor->model->pos[2] = 60.0f;
    gMiniGamePlayerActor->angle = 0;
    gMiniGameRivalActor->model->pos[0] = 0.0f;
    gMiniGameRivalActor->model->pos[1] = 0.0f;
    gMiniGameRivalActor->model->pos[2] = -60.0f;
    gMiniGameRivalActor->angle = 0x8000;
    if (gMiniGameLevel == 0) {
        gMiniGameBystander->model->pos[0] = -190.0f;
        gMiniGameBystander->model->pos[1] = 0.0f;
        gMiniGameBystander->model->pos[2] = 130.0f;
        gMiniGameBystander->angle = -0x2AAA;
    }
    actor = PartyGetMemberById(9);
    if (actor != NULL) {
        actor->flags &= ~1;
    }
}
