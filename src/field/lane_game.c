/*
 * A mini game played in lanes: a runner, targets to catch and hazards, with its
 * score.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"
#include "field_pad.h"
#include "field_camera.h"
#include "field_party.h"
#include "field_light.h"

#pragma oldas

/* a target goes up and down at the end of its lane, holding a thing to catch */
typedef struct {
    s32 flags;
    f32 height;  /* 0 is in reach */
    f32 target;  /* the height it goes to */
    f32 speed;
    s16 wait;    /* frames it stays there */
} LaneTarget;

#define LANE_TARGET_FULL 1 /* the thing has not been taken */

/* a number for each way, and the most that chance adds to it */
typedef struct {
    f32 out;
    f32 outRange;
    f32 back;
    f32 backRange;
} LaneRange;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    s32 color;
} QuadVert;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
} QuadDesc;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
    u32 colour;
} DigitVert;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} SquareVert;

/* the steps of the game, gLaneGameState */
enum {
    LANE_OFF,
    LANE_FADE_OUT,
    LANE_FADE_START,
    LANE_FADE_WAIT,
    LANE_SETUP,
    LANE_FADE_IN,
    LANE_FADE_IN_WAIT,
    LANE_READY,
    LANE_PLAY = 10,
    LANE_FINISH = 20,
    LANE_END_WAIT,
    LANE_RESTORE,
    LANE_RESTORE_WAIT,
    LANE_RESULT,
    /* the first level is shown before it is played */
    LANE_DEMO = 50,
    LANE_DEMO_WAIT,
    LANE_DEMO_TALK,
    LANE_DEMO_REACH,
    LANE_DEMO_RETURN,
    LANE_DEMO_END
};

/* what the runner does, gLaneGameRunnerAction; the lanes go from right to left */
enum {
    RUNNER_LANE_0,
    RUNNER_LANE_1,
    RUNNER_LANE_2,
    RUNNER_0_TO_1,
    RUNNER_1_TO_2,
    RUNNER_2_TO_1,
    RUNNER_1_TO_0,
    RUNNER_REACH_0,
    RUNNER_REACH_1,
    RUNNER_REACH_2,
    RUNNER_MISS_0,
    RUNNER_MISS_1,
    RUNNER_MISS_2,
    RUNNER_RETURN_0,
    RUNNER_RETURN_1,
    RUNNER_RETURN_2
};

/* the thing that falls on the runner, gLaneGameHazardState */
enum {
    HAZARD_WAIT,
    HAZARD_FALL,
    HAZARD_HIT, /* it holds the runner up */
    HAZARD_BOUNCE
};

#define LANE_X_START 4200.0f /* where the runner stands */
#define LANE_X_REACH 4360.0f /* and where it can reach the targets */
#define LANE_Z_0 1000.0f
#define LANE_Z_1 650.0f
#define LANE_Z_2 300.0f

extern s32 ScriptVarRead(s32, s32);
extern s16 gLaneGameState;
extern s16 gLaneGameLevel;
extern s16 gLaneGameGoalByLevel[];
extern QuadDesc gLaneGameStartQuad[];
extern QuadDesc gLaneGameFinishQuad[];
extern s8 gCamTiltEnabled;
extern s16 gLaneGameResult;
extern NJS_VECTOR gLaneGameSavedPosition;
extern s32 gLaneGameSavedAngle;
extern s16 gLaneGameSecondsLeft;
extern s16 gLaneGameSecondFrames;
extern s16 gLaneGameScore;
extern s16 gLaneGameTimer;
extern FieldActor *gLaneGameRunner;
extern LaneTarget gLaneGameTargets[3];
extern FieldNode *gLaneGameTargetModels[3];
extern void FldMoveCmdGlobalAdd11(s32, s32);
extern s32 FldMoveCmdGlobalAdd12(s32, f32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);
extern s16 gLaneGameRunnerShake;
extern s16 gLaneGameRunnerDelay;
extern f32 gLaneGameRunnerZ;
extern s16 gLaneGameCatchPressTimer;
extern s16 gLaneGameRunnerAction;
extern s16 gLaneGameCatchPause;
extern s16 gLaneGameStepCount;
extern s16 gLaneGameLane;
extern FieldNode *gLaneGameItemModels[3];
extern LaneRange gLaneGameTargetSpeeds[];
extern LaneRange gLaneGameTargetWaits[];
extern s16 gLaneGameHazardState;
extern s16 gLaneGameHazardDelay;
extern ChrModel *gLaneGameHazard;
extern f32 gLaneGameHazardVelocity[3];
extern s16 gLaneGameDropWaits[];
extern QuadDesc gLaneGameQuads[]; /* the frames of the score */
extern ChrModel *FldObjFindById(s32);

void LaneGamePlayerUpdate(void);
void LaneGameRunnerAct(void);
void LaneGameTargetsUpdate(void);
void LaneGameHazardUpdate(void);
void func_00231188(void);
void LaneGameDrawScore(void);
void LaneGameSetup(void);
f32 RandSpreadMiniGameDraw(f32 range);
f32 RandScaleMiniGameDraw(f32 range);
s32 LaneGameTryCatch(void);
void LaneGameQuadDraw(QuadDesc *q);
void DbgDrawTwoDigits(s32 x, s32 y, s32 number, s32 mode);
void DbgDrawDigit(s32 x, s32 y, s32 digit, s32 mode);

#define VEC_SUFFIX MiniGameDraw
#include "field_vec_funcs.h"

#define OBJ_SUFFIX MiniGameDraw
#include "field_obj_funcs.h"

#define LIGHT_SUFFIX MiniGameDraw
#define LightGetColor func_0022F990
#include "field_light_funcs.h"

void LaneGameStart(void) {
    if (gLaneGameState == LANE_OFF) {
        gLaneGameState = LANE_FADE_OUT;
        gLaneGameLevel = ScriptVarRead(0, 0x13) & 7;
    }
}

/* runs the mini game, and says how it ended */
s32 LaneGameUpdate(void) {
    NJS_VECTOR unused;

    switch (gLaneGameState) {
    case LANE_OFF:
        return;
    case LANE_FADE_OUT:
        gLaneGameState = LANE_FADE_START;
        break;
    case LANE_FADE_START:
        FldMoveCmdGlobalAdd11(0, 0);
        gLaneGameTimer = 0;
        gLaneGameState = LANE_FADE_WAIT;
        break;
    case LANE_FADE_WAIT:
        if (gLaneGameTimer == 0) {
            gLaneGameState = LANE_SETUP;
        }
        break;
    case LANE_SETUP:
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
            gLaneGameState = LANE_DEMO;
        } else {
            gLaneGameState = LANE_FADE_IN;
        }
        break;
    case LANE_FADE_IN:
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 45;
        gLaneGameState = LANE_FADE_IN_WAIT;
        break;
    case LANE_READY:
        LaneGameQuadDraw(gLaneGameStartQuad);
        if (gLaneGameTimer == 0) {
            gLaneGameState = LANE_PLAY;
        }
        break;
    case LANE_PLAY:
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
            gLaneGameState = LANE_FINISH;
        }
        if (gLaneGameSecondsLeft < 4 && gLaneGameSecondFrames == 30) {
            SndPlay(SndAlloc(0xDB9), 0xDB9);
        }
        break;
    case LANE_FINISH:
        LaneGameQuadDraw(gLaneGameFinishQuad);
        ChrObjSetFlags(gLaneGameRunner->model, CHR_MODEL_PLAYING, 0);
        if (gLaneGameTimer == 0 || gFieldPad->pressed & PAD_B) {
            FldMoveCmdGlobalAdd12(30, 1.0f);
            gLaneGameTimer = 30;
            gLaneGameState = LANE_END_WAIT;
        }
        break;
    case LANE_END_WAIT:
        if (gLaneGameTimer == 0) {
            gLaneGameState = LANE_RESTORE;
        }
        break;
    case LANE_RESTORE:
        gLaneGameRunner->attr &= ~0x40;
        ChrObjSetFlags(gLaneGameRunner->model, CHR_MODEL_PLAYING, 1);
        ChrObjSetMotionNumber(gLaneGameRunner->model, 0);
        gLaneGameRunner->model->pos[0] = gLaneGameSavedPosition.x;
        gLaneGameRunner->model->pos[1] = gLaneGameSavedPosition.y;
        gLaneGameRunner->model->pos[2] = gLaneGameSavedPosition.z;
        gLaneGameRunner->direction = gLaneGameSavedAngle;
        gLaneGameState = LANE_RESTORE_WAIT;
        break;
    case LANE_RESTORE_WAIT:
        gLaneGameState = LANE_RESULT;
        break;
    case LANE_RESULT:
        gLaneGameState = LANE_OFF;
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
    case LANE_DEMO:
        gLaneGameTargets[0].height = -150.0f;
        gLaneGameTargets[1].height = -50.0f;
        gLaneGameTargets[2].height = -250.0f;
        gLaneGameTargetModels[0]->pos[1] = gLaneGameTargets[0].height + -1050.0f;
        gLaneGameTargetModels[1]->pos[1] = gLaneGameTargets[1].height + -1050.0f;
        gLaneGameTargetModels[2]->pos[1] = gLaneGameTargets[2].height + -1050.0f;
        FldMoveCmdGlobalAdd12(30, 0.0f);
        gLaneGameTimer = 75;
        gLaneGameState = LANE_DEMO_WAIT;
        break;
    case LANE_DEMO_WAIT:
        if (gLaneGameTimer == 0) {
            ScriptVarWrite(0, 0x13C, 1);
            gLaneGameState = LANE_DEMO_TALK;
        }
        break;
    case LANE_DEMO_TALK:
        if (ScriptVarRead(0, 0x13C) == 2) {
            ChrObjSetMotionNumber(gLaneGameRunner->model, 3);
            gLaneGameRunner->direction = -0x4000;
            gLaneGameState = LANE_DEMO_REACH;
        }
        break;
    case LANE_DEMO_REACH:
        gLaneGameRunner->model->pos[0] += 53.4f;
        if (gLaneGameRunner->model->pos[0] >= LANE_X_REACH) {
            LaneGameTryCatch();
            gLaneGameRunner->direction = 0x4000;
            gLaneGameState = LANE_DEMO_RETURN;
        }
        break;
    case LANE_DEMO_RETURN:
        gLaneGameRunner->model->pos[0] -= 53.4f;
        if (gLaneGameRunner->model->pos[0] <= LANE_X_START) {
            gLaneGameRunner->model->pos[0] = LANE_X_START;
            ChrObjSetMotionNumber(gLaneGameRunner->model, 1);
            gLaneGameRunner->direction = -0x4000;
            gLaneGameTimer = 30;
            gLaneGameState = LANE_DEMO_END;
        }
        break;
    case LANE_FADE_IN_WAIT:
    case LANE_DEMO_END:
        if (gLaneGameTimer == 0) {
            SndPlay(SndAlloc(0xDB8), 0xDB8);
            gLaneGameTimer = 30;
            gLaneGameState = LANE_READY;
        }
        break;
    }
    if (gLaneGameTimer > 0) {
        gLaneGameTimer--;
    }
    if (gLaneGameState >= LANE_FADE_IN && gLaneGameState < LANE_RESTORE) {
        LaneGameDrawScore();
    }
    if (gLaneGameState >= LANE_DEMO && gLaneGameState <= LANE_DEMO_END) {
        LaneGameDrawScore();
    }
    return gLaneGameResult;
}

void LaneGamePlayerUpdate(void) {
    if (gLaneGameRunnerDelay > 0) {
        if (gLaneGameRunnerShake >= 0) {
            gLaneGameRunnerShake = -1;
            gLaneGameRunner->model->pos[2] += 2.0f;
        } else {
            gLaneGameRunnerShake = 1;
            gLaneGameRunner->model->pos[2] -= 2.0f;
        }
        gLaneGameRunner->direction = -0x4000;
        ChrObjSetMotionNumber(gLaneGameRunner->model, 1);
        return;
    }
    if (gLaneGameRunnerShake == 0) {
        gLaneGameRunnerZ = gLaneGameRunner->model->pos[2];
    } else {
        gLaneGameRunnerShake = 0;
        gLaneGameRunner->model->pos[2] = gLaneGameRunnerZ;
    }
    if (gLaneGameCatchPressTimer > 0) {
        gLaneGameCatchPressTimer--;
    } else if (gFieldPad->pressed & PAD_A) {
        gLaneGameCatchPressTimer = 5;
    }
    switch (gLaneGameRunnerAction) {
    case RUNNER_LANE_0:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = RUNNER_REACH_0;
        } else if (gFieldPad->held & PAD_RIGHT) {
            gLaneGameRunnerAction = RUNNER_0_TO_1;
        }
        break;
    case RUNNER_LANE_1:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = RUNNER_REACH_1;
        } else if (gFieldPad->held & PAD_RIGHT) {
            gLaneGameRunnerAction = RUNNER_1_TO_2;
        } else if (gFieldPad->held & PAD_LEFT) {
            gLaneGameRunnerAction = RUNNER_1_TO_0;
        }
        break;
    case RUNNER_LANE_2:
        if (gLaneGameCatchPressTimer > 0) {
            gLaneGameRunnerAction = RUNNER_REACH_2;
        } else if (gFieldPad->held & PAD_LEFT) {
            gLaneGameRunnerAction = RUNNER_2_TO_1;
        }
        break;
    case RUNNER_0_TO_1:
        if (gLaneGameRunner->model->pos[2] <= LANE_Z_1) {
            if (gFieldPad->held & PAD_RIGHT) {
                gLaneGameRunnerAction = RUNNER_1_TO_2;
            } else {
                gLaneGameRunnerAction = RUNNER_LANE_1;
            }
        } else if (gFieldPad->held & PAD_LEFT) {
            gLaneGameRunnerAction = RUNNER_1_TO_0;
        }
        break;
    case RUNNER_1_TO_2:
        if (gLaneGameRunner->model->pos[2] <= LANE_Z_2) {
            gLaneGameRunnerAction = RUNNER_LANE_2;
        } else if (gFieldPad->held & PAD_LEFT) {
            gLaneGameRunnerAction = RUNNER_2_TO_1;
        }
        break;
    case RUNNER_2_TO_1:
        if (gLaneGameRunner->model->pos[2] >= LANE_Z_1) {
            if (gFieldPad->held & PAD_LEFT) {
                gLaneGameRunnerAction = RUNNER_1_TO_0;
            } else {
                gLaneGameRunnerAction = RUNNER_LANE_1;
            }
        } else if (gFieldPad->held & PAD_RIGHT) {
            gLaneGameRunnerAction = RUNNER_1_TO_2;
        }
        break;
    case RUNNER_1_TO_0:
        if (gLaneGameRunner->model->pos[2] >= LANE_Z_0) {
            gLaneGameRunnerAction = RUNNER_LANE_0;
        } else if (gFieldPad->held & PAD_RIGHT) {
            gLaneGameRunnerAction = RUNNER_0_TO_1;
        }
        break;
    case RUNNER_REACH_0:
        if (gLaneGameRunner->model->pos[0] >= LANE_X_REACH) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = RUNNER_RETURN_0;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = RUNNER_MISS_0;
            }
        }
        break;
    case RUNNER_REACH_1:
        if (gLaneGameRunner->model->pos[0] >= LANE_X_REACH) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = RUNNER_RETURN_1;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = RUNNER_MISS_1;
            }
        }
        break;
    case RUNNER_REACH_2:
        if (gLaneGameRunner->model->pos[0] >= LANE_X_REACH) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = RUNNER_RETURN_2;
            } else {
                gLaneGameCatchPause = 10;
                gLaneGameRunnerAction = RUNNER_MISS_2;
            }
        }
        break;
    case RUNNER_MISS_0:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = RUNNER_RETURN_0;
        }
        break;
    case RUNNER_MISS_1:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = RUNNER_RETURN_1;
        }
        break;
    case RUNNER_MISS_2:
        if (gLaneGameCatchPause > 0) {
            gLaneGameCatchPause--;
        } else {
            gLaneGameRunnerAction = RUNNER_RETURN_2;
        }
        break;
    case RUNNER_RETURN_0:
        if (gLaneGameRunner->model->pos[0] <= LANE_X_START) {
            if (gFieldPad->held & PAD_RIGHT) {
                gLaneGameRunnerAction = RUNNER_0_TO_1;
            } else {
                gLaneGameRunnerAction = RUNNER_LANE_0;
            }
        }
        break;
    case RUNNER_RETURN_1:
        if (gLaneGameRunner->model->pos[0] <= LANE_X_START) {
            if (gFieldPad->held & PAD_RIGHT) {
                gLaneGameRunnerAction = RUNNER_1_TO_2;
            } else if (gFieldPad->held & PAD_LEFT) {
                gLaneGameRunnerAction = RUNNER_1_TO_0;
            } else {
                gLaneGameRunnerAction = RUNNER_LANE_1;
            }
        }
        break;
    case RUNNER_RETURN_2:
        if (gLaneGameRunner->model->pos[0] <= LANE_X_START) {
            if (gFieldPad->held & PAD_RIGHT) {
                gLaneGameRunnerAction = RUNNER_2_TO_1;
            } else {
                gLaneGameRunnerAction = RUNNER_LANE_2;
            }
        }
        break;
    }
}

void LaneGameRunnerAct(void) {
    ChrModel *model;
    s32 count;

    if (gLaneGameRunnerDelay > 0) {
        return;
    }
    switch (gLaneGameRunnerAction) {
    case RUNNER_LANE_0:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = -0x4000;
        model->pos[0] = LANE_X_START;
        model->pos[2] = LANE_Z_0;
        ChrObjSetMotionNumber(model, 1);
        gLaneGameLane = 0;
        break;
    case RUNNER_LANE_1:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = -0x4000;
        model->pos[0] = LANE_X_START;
        model->pos[2] = LANE_Z_1;
        ChrObjSetMotionNumber(model, 1);
        gLaneGameLane = 1;
        break;
    case RUNNER_LANE_2:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = -0x4000;
        model->pos[0] = LANE_X_START;
        model->pos[2] = LANE_Z_2;
        ChrObjSetMotionNumber(model, 1);
        gLaneGameLane = 2;
        break;
    case RUNNER_0_TO_1:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = 0;
        model->pos[0] = LANE_X_START;
        model->pos[2] -= 50.0f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case RUNNER_1_TO_2:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = 0;
        model->pos[0] = LANE_X_START;
        model->pos[2] -= 50.0f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case RUNNER_2_TO_1:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = 0x8000;
        model->pos[0] = LANE_X_START;
        model->pos[2] += 50.0f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case RUNNER_1_TO_0:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = 0x8000;
        model->pos[0] = LANE_X_START;
        model->pos[2] += 50.0f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case RUNNER_REACH_0:
    case RUNNER_REACH_1:
    case RUNNER_REACH_2:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = -0x4000;
        model->pos[0] += 53.4f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameStepCount++;
        break;
    case RUNNER_MISS_0:
    case RUNNER_MISS_1:
    case RUNNER_MISS_2:
        gLaneGameRunner->direction = -0x4000;
        gLaneGameRunner->model->pos[0] = LANE_X_REACH;
        ChrObjSetMotionNumber(gLaneGameRunner->model, 1);
        break;
    case RUNNER_RETURN_0:
    case RUNNER_RETURN_1:
    case RUNNER_RETURN_2:
        model = gLaneGameRunner->model;
        gLaneGameRunner->direction = 0x4000;
        model->pos[0] -= 53.4f;
        ChrObjSetMotionNumber(model, 3);
        gLaneGameStepCount++;
        break;
    }
    if (gLaneGameStepCount >= 11) {
        gLaneGameStepCount = 0;
        SndPlay(SndAlloc(0xDB6), 0xDB6);
    }
}

void LaneGameTargetsUpdate(void) {
    f32 v[3];
    FieldLight *light;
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
        if (gLaneGameTargets[i].height < gLaneGameTargets[i].target) {
            gLaneGameTargets[i].height += gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].height > gLaneGameTargets[i].target) {
                gLaneGameTargets[i].height = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].height > gLaneGameTargets[i].target) {
            gLaneGameTargets[i].height -= gLaneGameTargets[i].speed;
            if (gLaneGameTargets[i].height < gLaneGameTargets[i].target) {
                gLaneGameTargets[i].height = gLaneGameTargets[i].target;
            }
        } else if (gLaneGameTargets[i].wait > 0) {
            gLaneGameTargets[i].wait--;
        } else if (gLaneGameTargets[i].height == -700.0f) {
            gLaneGameTargets[i].flags |= LANE_TARGET_FULL;
            gLaneGameItemModels[i]->state &= ~FIELD_NODE_NO_DRAW;
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        } else if (gLaneGameTargets[i].flags & LANE_TARGET_FULL) {
            gLaneGameTargets[i].target = 0.0f - RandSpreadMiniGameDraw(120.0f);
            gLaneGameTargets[i].speed = gLaneGameTargetSpeeds[gLaneGameLevel].out + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].outRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].out + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].outRange);
        } else {
            gLaneGameTargets[i].target = -700.0f;
            gLaneGameTargets[i].speed =
                gLaneGameTargetSpeeds[gLaneGameLevel].back + RandScaleMiniGameDraw(gLaneGameTargetSpeeds[gLaneGameLevel].backRange);
            gLaneGameTargets[i].wait = gLaneGameTargetWaits[rank].back + RandScaleMiniGameDraw(gLaneGameTargetWaits[rank].backRange);
        }
        gLaneGameTargetModels[i]->pos[1] = gLaneGameTargets[i].height + -1050.0f;
    }
    for (i = 0; i < 3 && (light = FldPointLightFindById(i + 4)) != NULL; i++) {
        v[0] = 4500.0f;
        v[1] = gLaneGameTargets[i].height + 130.0f;
        v[2] = 1000.0f - i * 350.0f;
        LightSetPositionMiniGameDraw(light, v);
        if (gLaneGameTargets[i].flags & LANE_TARGET_FULL) {
            LightOnMiniGameDraw(light);
        } else {
            LightOffMiniGameDraw(light);
        }
    }
}

void LaneGameHazardUpdate(void) {
    ChrModel *obj;
    ChrModel *runner;
    f32 range;
    f32 dx;
    f32 dy;
    f32 dz;
    if (gLaneGameLevel == 0) {
        return;
    }
    switch (gLaneGameHazardState) {
    case HAZARD_WAIT:
        if (gLaneGameHazardDelay > 0) {
            gLaneGameHazardDelay--;
            break;
        }
        range = RandScaleMiniGameDraw(3.0f);
        gLaneGameHazard->pos[1] = 300.0f;
        gLaneGameHazard->pos[0] = LANE_X_REACH;
        if (range < 1.0f) {
            gLaneGameHazard->pos[2] = LANE_Z_0;
        } else if (range < 2.0f) {
            gLaneGameHazard->pos[2] = LANE_Z_1;
        } else {
            gLaneGameHazard->pos[2] = LANE_Z_2;
        }
        gLaneGameHazardVelocity[0] = 0.0f;
        gLaneGameHazardState = HAZARD_FALL;
        gLaneGameHazardVelocity[1] = -28.0f;
        gLaneGameHazard->flags &= ~FIELD_NODE_NO_DRAW;
        gLaneGameHazardVelocity[2] = 0.0f;
        break;
    case HAZARD_FALL:
        gLaneGameHazardVelocity[1] += -4.0f;
        obj = gLaneGameHazard;
        runner = gLaneGameRunner->model;
        obj->pos[0] += gLaneGameHazardVelocity[0];
        obj->pos[1] += gLaneGameHazardVelocity[1];
        obj->pos[2] += gLaneGameHazardVelocity[2];
        dz = obj->pos[2] - runner->pos[2];
        dx = obj->pos[0] - runner->pos[0];
        dy = obj->pos[1] - runner->pos[1];
        if ((njSqrt((dx * dx) + (dz * dz)) < 20.0f) && (__builtin_fabsf(dy) < 40.0f)) {
            gLaneGameRunnerDelay = 150;
            gLaneGameHazardState = HAZARD_HIT;
            SndPlay(SndAlloc(0xDB7), 0xDB7);
        }
        if (gLaneGameHazard->pos[1] < (-100.0f)) {
            gLaneGameHazardState = HAZARD_BOUNCE;
        }
        break;
    case HAZARD_HIT:
        if (gLaneGameRunnerDelay > 0) {
            gLaneGameRunnerDelay--;
            gLaneGameHazard->pos[0] = gLaneGameRunner->model->pos[0];
            gLaneGameHazard->pos[1] = gLaneGameRunner->model->pos[1];
            gLaneGameHazard->pos[2] = gLaneGameRunner->model->pos[2];
            break;
        }
        gLaneGameHazardVelocity[0] = RandScaleMiniGameDraw(15.0f);
        gLaneGameHazardVelocity[1] = 0.0f;
        gLaneGameHazardVelocity[2] = RandSpreadMiniGameDraw(15.0f);
        gLaneGameHazardState = HAZARD_BOUNCE;
        break;
    case HAZARD_BOUNCE:
        gLaneGameHazardVelocity[1] += -4.0f;

        gLaneGameHazard->pos[0] += gLaneGameHazardVelocity[0];
        gLaneGameHazard->pos[1] += gLaneGameHazardVelocity[1];
        gLaneGameHazard->pos[2] += gLaneGameHazardVelocity[2];
        if (gLaneGameHazard->pos[1] < (-500.0f)) {
            gLaneGameHazard->flags |= FIELD_NODE_NO_DRAW;
            gLaneGameHazardState = HAZARD_WAIT;
            gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(30.0f);
        }
        break;
    }
}

void func_00231188(void) {
}

void LaneGameDrawScore(void) {
    LaneGameQuadDraw(&gLaneGameQuads[0]);
    DbgDrawTwoDigits(0x34, 0x4C, gLaneGameSecondsLeft, 0);
    LaneGameQuadDraw(&gLaneGameQuads[1]);
    DbgDrawTwoDigits(0x1D6, 0x17A, gLaneGameScore, 1);
    LaneGameQuadDraw(&gLaneGameQuads[4]);
    DbgDrawTwoDigits(0x224, 0x19A, gLaneGameGoalByLevel[gLaneGameLevel], 2);
}

void LaneGameSetup(void) {
    ChrModel *course;
    s32 i;

    gLaneGameResult = -1;
    gLaneGameSecondsLeft = 30;
    gLaneGameSecondFrames = 30;
    gLaneGameScore = 0;
    gLaneGameRunner = PartyGetMemberById(1);
    gLaneGameRunner->attr |= 0x40;
    gLaneGameSavedPosition.x = gLaneGameRunner->model->pos[0];
    gLaneGameSavedPosition.y = gLaneGameRunner->model->pos[1];
    gLaneGameSavedPosition.z = gLaneGameRunner->model->pos[2];
    gLaneGameSavedAngle = gLaneGameRunner->direction;
    gLaneGameRunnerAction = RUNNER_LANE_1;
    gLaneGameLane = 1;
    gLaneGameRunner->model->pos[0] = LANE_X_START;
    gLaneGameRunner->model->pos[1] = 0.0f;
    gLaneGameRunner->model->pos[2] = LANE_Z_1;
    gLaneGameRunner->direction = -0x4000;
    ChrObjSetMotionNumber(gLaneGameRunner->model, 1);
    ChrObjSetMotionFrame(gLaneGameRunner->model, 0.0f);
    gLaneGameCatchPressTimer = 0;
    gLaneGameCatchPause = 0;
    gLaneGameRunnerDelay = 0;
    gLaneGameStepCount = 0;
    course = FldObjFindById(1);
    gLaneGameTargetModels[0] = ChrModelFindPart(course, 1);
    gLaneGameTargetModels[1] = ChrModelFindPart(course, 2);
    gLaneGameTargetModels[2] = ChrModelFindPart(course, 3);
    gLaneGameItemModels[0] = ChrModelFindPart(course, 4);
    gLaneGameItemModels[1] = ChrModelFindPart(course, 5);
    gLaneGameItemModels[2] = ChrModelFindPart(course, 6);
    gLaneGameTargetModels[0]->state &= ~FIELD_NODE_NO_TRANSLATE;
    gLaneGameTargetModels[1]->state &= ~FIELD_NODE_NO_TRANSLATE;
    gLaneGameTargetModels[2]->state &= ~FIELD_NODE_NO_TRANSLATE;
    gLaneGameItemModels[0]->state &= ~FIELD_NODE_NO_DRAW;
    gLaneGameItemModels[1]->state &= ~FIELD_NODE_NO_DRAW;
    gLaneGameItemModels[2]->state &= ~FIELD_NODE_NO_DRAW;
    for (i = 0; i < 3; i++) {
        gLaneGameTargets[i].flags = LANE_TARGET_FULL;
        gLaneGameTargets[i].height = gLaneGameTargets[i].target = -700.0f;
        gLaneGameTargets[i].speed = 0;
        gLaneGameTargets[i].wait = 0;
    }
    LaneGameTargetsUpdate();
    gLaneGameHazard = FldObjFindById(2);
    gLaneGameHazard->flags |= FIELD_NODE_NO_DRAW;
    gLaneGameHazardState = HAZARD_WAIT;
    gLaneGameHazardDelay = gLaneGameDropWaits[gLaneGameLevel] + RandScaleMiniGameDraw(60.0f);
}

f32 RandSpreadMiniGameDraw(f32 range) {
    return (((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * (2.0f * range);
}

f32 RandScaleMiniGameDraw(f32 range) {
    return (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * range;
}

s32 LaneGameTryCatch(void) {
    s32 i = gLaneGameLane;
    LaneTarget *e = &gLaneGameTargets[i];
    s32 flags = e->flags;
    s32 result = 0;

    if ((flags & LANE_TARGET_FULL) && __builtin_fabsf(e->height - 0.0f) < 70.0f) {
        e->flags = flags & ~LANE_TARGET_FULL;
        result = 1;
        gLaneGameItemModels[i]->state |= FIELD_NODE_NO_DRAW;
        gLaneGameScore++;
        SndPlay(SndAlloc(9), 9);
    }
    return result;
}

void LaneGameQuadDraw(QuadDesc *q) {
    QuadVert v[4];
    f32 x = q->x;
    f32 y = q->y;
    f32 y1 = y + q->h;
    f32 x1 = x + q->w;
    f32 z = q->z;
    s32 color = q->color;
    f32 u0 = q->u0;
    f32 v0 = q->v0;
    f32 v1 = q->v1;
    f32 u1 = q->u1;
    v[0].x = x;
    v[0].y = y;
    v[0].z = z;
    v[0].u = u0;
    v[0].v = v0;
    v[0].color = color;
    v[1].x = x;
    v[1].y = y1;
    v[1].z = z;
    v[1].u = u0;
    v[1].v = v1;
    v[1].color = color;
    v[2].x = x + q->w;
    v[2].y = y;
    v[2].z = z;
    v[2].u = u1;
    v[2].v = v0;
    v[2].color = color;
    v[3].x = x + q->w;
    v[3].y = y1;
    v[3].z = z;
    v[3].u = u1;
    v[3].v = v1;
    v[3].color = color;
    njDrawTexture(v, 4, 0x64, 1);
}

void DbgDrawTwoDigits(s32 x, s32 y, s32 number, s32 mode) {
    s32 ones = number % 10;

    DbgDrawDigit(x, y, number / 10, mode);
    DbgDrawDigit(x + 0x1F, y, ones, mode);
}

void DbgDrawDigit(s32 x, s32 y, s32 digit, s32 mode) {
    DigitVert quad[4];
    s32 size;
    if (digit < 8) {
        quad[0].t = 0.0f;
        quad[3].t = 0.125f;
    } else {
        quad[0].t = 0.25f;
        quad[3].t = 0.375f;
    }
    if (digit >= 8) {
        digit -= 8;
    }
    quad[0].s = digit * 0.125;
    quad[3].s = (digit * 0.125) + 0.125;
    switch (mode) {
        case 0:
            size = 0x20;
            break;
        case 1:
            size = 0x40;
            y += 4;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
        case 2:
            size = 0x20;
            quad[0].t = quad[0].t + 0.5;
            quad[3].t = quad[3].t + 0.625;
            break;
    }
    quad[0].x = x;
    quad[0].y = y;
    quad[0].z = 0.5f;
    quad[0].colour = 0xFFFFFFFF;
    quad[1].x = x;
    quad[1].y = y + size;
    quad[1].z = 0.5f;
    quad[1].s = quad[0].s;
    quad[1].t = quad[3].t;
    quad[1].colour = 0xFFFFFFFF;
    quad[2].x = x + 27;
    quad[2].y = y;
    quad[2].z = 0.5f;
    quad[2].s = quad[3].s;
    quad[2].t = quad[0].t;
    quad[2].colour = 0xFFFFFFFF;
    quad[3].x = x + 27;
    quad[3].y = y + size;
    quad[3].z = 0.5f;
    quad[3].colour = 0xFFFFFFFF;
    SLOT_AS_INT(njDrawTexture)(quad, 4, 0x64, 1);
}

void LaneGameDrawSquare(f32 x, f32 y, f32 z) {
    SquareVert v[4];
    v[0].color = -1;
    v[1].color = -1;
    v[2].color = -1;
    v[3].color = -1;
    v[0].x = x;
    v[0].y = y + 25.0f;
    v[0].z = z + 25.0f;
    v[1].x = x;
    v[1].y = y - 25.0f;
    v[1].z = z + 25.0f;
    v[2].x = x;
    v[2].y = y + 25.0f;
    v[2].z = z - 25.0f;
    v[3].x = x;
    v[3].y = y - 25.0f;
    v[3].z = z - 25.0f;
    ((void (*)(SquareVert *, s32, s32)) *(s32 *) njDrawPolygon3DExSlot)(v, 4, 0);
}
