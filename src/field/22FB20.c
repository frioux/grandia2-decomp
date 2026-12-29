#include "common.h"
#include "field_pad.h"
#include "field_camera.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec pos;
} MiniBody;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 yaw;
    MiniBody *body;
} MiniActor;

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

extern s16 gLaneGameState;
extern s16 gLaneGameLevel;
extern s16 gLaneGameGoalByLevel[];
extern s32 gLaneGameStartQuad[];
extern s32 gLaneGameFinishQuad[];
extern s8 gCamTiltEnabled;
extern s16 gLaneGameResult;
extern Vec gLaneGameSavedPosition;
extern s32 gLaneGameSavedAngle;
extern s16 gLaneGameSecondsLeft;
extern s16 gLaneGameSecondFrames;
extern s16 gLaneGameScore;
extern s16 gLaneGameTimer;
extern MiniActor *gLaneGameRunner;
extern S2498B8 gLaneGameTargets[3];
extern S2498F8 *gLaneGameTargetModels[3];

extern void FldMoveCmdGlobalAdd11(s32, s32);
extern s32 FldMoveCmdGlobalAdd12(s32, f32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 ScriptVarRead(s32, s32);
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);
extern void ChrObjSetMotionNumberMiniGameDraw(MiniBody *, s32);
extern void ChrObjSetFlagsMiniGameDraw(MiniBody *, s32, s32);
extern void LaneGamePlayerUpdate(void);
extern void LaneGameRunnerAct(void);
extern void LaneGameTargetsUpdate(void);
extern void LaneGameHazardUpdate(void);
extern void func_00231188(void);
extern void LaneGameDrawScore(void);
extern void LaneGameSetup(void);
extern s32 LaneGameTryCatch(void);
extern void LaneGameQuadDraw(s32 *);

/* runs the mini game, and says how it ended */
s32 LaneGameUpdate(void) {
    Vec unused;

    switch (gLaneGameState) {
    case 0:
        return;
    case 1:
        gLaneGameState = 2;
        break;
    case 2:
        FldMoveCmdGlobalAdd11(0, 0);
        gLaneGameTimer = 0;
        gLaneGameState = 3;
        break;
    case 3:
        if (gLaneGameTimer == 0) {
            gLaneGameState = 4;
        }
        break;
    case 4:
        LaneGameSetup();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        gCamTiltEnabled = 0;
        camField.lookAt[0] = 4500.0f;
        camField.lookAt[1] = 80.0f;
        camField.lookAt[2] = 640.0f;
        camField.pitch = 0xB60;
        camField.yaw = 0x4000;
        camField.zoom = 0.88f;
        if (gLaneGameLevel == 0) {
            gLaneGameState = 50;
        } else {
            gLaneGameState = 5;
        }
        break;
    case 5:
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 45;
        gLaneGameState = 6;
        break;
    case 7:
        LaneGameQuadDraw(gLaneGameStartQuad);
        if (gLaneGameTimer == 0) {
            gLaneGameState = 10;
        }
        break;
    case 10:
        LaneGameTargetsUpdate();
        LaneGameHazardUpdate();
        LaneGamePlayerUpdate();
        LaneGameRunnerAct();
        func_00231188();
        if (gLaneGameSecondFrames > 0) {
            gLaneGameSecondFrames--;
            if (gLaneGameSecondFrames == 0) {
                gLaneGameSecondFrames = 30;
                gLaneGameSecondsLeft--;
            }
        }
        if (gLaneGameSecondsLeft == 0) {
            SndPlay(SndAlloc(0xDBA), 0xDBA);
            gLaneGameTimer = 150;
            gLaneGameState = 20;
        }
        if (gLaneGameSecondsLeft < 4 && gLaneGameSecondFrames == 30) {
            SndPlay(SndAlloc(0xDB9), 0xDB9);
        }
        break;
    case 20:
        LaneGameQuadDraw(gLaneGameFinishQuad);
        ChrObjSetFlagsMiniGameDraw(gLaneGameRunner->body, 0x1000, 0);
        if (gLaneGameTimer == 0 || gFieldPad->pressed & 2) {
            FldMoveCmdGlobalAdd12(30, 1.0f);
            gLaneGameTimer = 30;
            gLaneGameState = 21;
        }
        break;
    case 21:
        if (gLaneGameTimer == 0) {
            gLaneGameState = 22;
        }
        break;
    case 22:
        gLaneGameRunner->flags &= ~0x40;
        ChrObjSetFlagsMiniGameDraw(gLaneGameRunner->body, 0x1000, 1);
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 0);
        gLaneGameRunner->body->pos.x = gLaneGameSavedPosition.x;
        gLaneGameRunner->body->pos.y = gLaneGameSavedPosition.y;
        gLaneGameRunner->body->pos.z = gLaneGameSavedPosition.z;
        gLaneGameRunner->yaw = gLaneGameSavedAngle;
        gLaneGameState = 23;
        break;
    case 23:
        gLaneGameState = 24;
        break;
    case 24:
        gLaneGameState = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0x16C1;
        gCamTiltEnabled = 1;
        camField.zoom = 1.0f;
        if (gLaneGameScore >= gLaneGameGoalByLevel[gLaneGameLevel]) {
            ScriptVarWrite(0, 0x12, 2);
            gLaneGameResult = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            gLaneGameResult = 0;
        }
        break;
    case 50:
        gLaneGameTargets[0].x = -150.0f;
        gLaneGameTargets[1].x = -50.0f;
        gLaneGameTargets[2].x = -250.0f;
        gLaneGameTargetModels[0]->x = gLaneGameTargets[0].x + -1050.0f;
        gLaneGameTargetModels[1]->x = gLaneGameTargets[1].x + -1050.0f;
        gLaneGameTargetModels[2]->x = gLaneGameTargets[2].x + -1050.0f;
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 75;
        gLaneGameState = 51;
        break;
    case 51:
        if (gLaneGameTimer == 0) {
            ScriptVarWrite(0, 0x13C, 1);
            gLaneGameState = 52;
        }
        break;
    case 52:
        if (ScriptVarRead(0, 0x13C) == 2) {
            ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 3);
            gLaneGameRunner->yaw = -0x4000;
            gLaneGameState = 53;
        }
        break;
    case 53:
        gLaneGameRunner->body->pos.x += 53.4f;
        if (gLaneGameRunner->body->pos.x >= 4360.0f) {
            LaneGameTryCatch();
            gLaneGameRunner->yaw = 0x4000;
            gLaneGameState = 54;
        }
        break;
    case 54:
        gLaneGameRunner->body->pos.x -= 53.4f;
        if (gLaneGameRunner->body->pos.x <= 4200.0f) {
            gLaneGameRunner->body->pos.x = 4200.0f;
            ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
            gLaneGameRunner->yaw = -0x4000;
            gLaneGameTimer = 30;
            gLaneGameState = 55;
        }
        break;
    case 6:
    case 55:
        if (gLaneGameTimer == 0) {
            SndPlay(SndAlloc(0xDB8), 0xDB8);
            gLaneGameTimer = 30;
            gLaneGameState = 7;
        }
        break;
    }
    if (gLaneGameTimer > 0) {
        gLaneGameTimer--;
    }
    if (gLaneGameState >= 5 && gLaneGameState < 22) {
        LaneGameDrawScore();
    }
    if (gLaneGameState >= 50 && gLaneGameState < 56) {
        LaneGameDrawScore();
    }
    return gLaneGameResult;
}
