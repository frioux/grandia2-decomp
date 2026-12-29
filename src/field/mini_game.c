/*
 * The arm wrestling mini game: the player, whose strength is how far the right
 * trigger is pulled, against a rival, the best of three rounds, with its gauges
 * and sounds.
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
#include "field_quad.h"
#include "field_tenant.h"
#include "field_wipe.h"
#include "ninja.h"

enum {
    MINI_GAME_OFF = 0,
    MINI_GAME_STARTED,
    MINI_GAME_START_WAIT,
    MINI_GAME_START_WAIT_2,
    MINI_GAME_SETUP = 5,
    MINI_GAME_ROUND = 10,
    MINI_GAME_WIPE_IN,
    MINI_GAME_WIPE_IN_WAIT,
    MINI_GAME_ROUND_NUMBER,     /* shows which round it is */
    MINI_GAME_ROUND_NUMBER_WAIT,
    MINI_GAME_READY,            /* the bars run together; the nearer the trigger to their meeting, */
    MINI_GAME_READY_WAIT,       /* the better the player's grip */
    MINI_GAME_LATE,             /* they have met and the trigger is not pulled yet */
    MINI_GAME_GRIP,
    MINI_GAME_PULL,
    MINI_GAME_WON,              /* by one or the other */
    MINI_GAME_WON_WAIT,
    MINI_GAME_WIPE_OUT_WAIT,
    MINI_GAME_END = 30,
    MINI_GAME_END_WAIT,
    MINI_GAME_RESTORE,          /* puts everybody back */
    MINI_GAME_RESTORE_WAIT,
    MINI_GAME_RESULT,
    MINI_GAME_SCRIPT = 50       /* level 0: waits for the script */
};

typedef struct {
    f32 stamina; /* up to 65535 */
    f32 power;
    f32 drain;   /* stamina that a unit of power takes */
    f32 grip;    /* 0.5 to 1, by who was ready first; grows back */
    s32 bonus;   /* frames of recovery the player has earned by tapping */
    f32 goal;    /* what the power moves towards */
} Puller;

/* how far the arms lean: positive towards the player's win */
typedef struct {
    f32 lean;
} MiniGameArm;

extern s32 ScriptVarRead(s32, s32);
extern s16 gMiniGameState;
extern s16 gMiniGameLevel;
extern s16 gMiniGameSoundCount;
extern s32 gMiniGameSound;
extern FieldQuad gMiniGameQuads[];
extern s16 gMiniGameResult;
extern f32 gMiniGameSavedPositions[2][3];
extern s32 gMiniGameSavedAngles[2];
extern s16 gMiniGameRound;
extern s16 gMiniGameWins[2];
extern MiniGameArm gMiniGameArm;
extern s16 gMiniGameClockMinutes;
extern s16 gMiniGameClockSeconds;
extern s16 gMiniGameClockFrames;
extern s16 gMiniGameStartTiming;
extern s16 gMiniGameTimer;
extern s16 gFieldBarSlideFrame;
extern s16 gMiniGameGoTimer;
extern s16 gMiniGameScriptedDelay;
extern FieldActor *gMiniGamePlayerActor;
extern TenantChr *gMiniGameRivalActor;
extern void ScriptVarWrite(s32, s32, s32);
extern s32 SndAlloc(s32);
extern void SndFree(s32);
extern s32 SndPlay(s32, s32);
extern Puller *gMiniGamePlayer;
extern s16 gMiniGameBoostTimer;
extern Puller *gMiniGameRival;
extern f32 gMiniGameRivalFinishValues[];
extern f32 gMiniGameRivalPhaseValues[][4];
extern s16 gMiniGameRivalPhaseTimer;
extern s16 gMiniGameRivalPhase;
extern f32 gMiniGameRecoveryByLevel[];
extern f32 gMiniGameArmBoost;
extern Puller gMiniGamePullers[2];
extern f32 gMiniGameGaugeFrameTops[];
extern NJS_TEXTURE_VTX gMiniGameGaugeFrameVerts[];
extern NJS_POLYGON_VTX gFieldBarSlideVerts[];
extern s32 __fixunssfsi(f32);
extern s16 gMiniGameSoundDelay;
extern s16 gMiniGameFallSoundDone;
extern s16 gMiniGameEmptySoundDone;
extern s16 gMiniGameSoundTimer;
extern FieldActor *gMiniGameBystander;
extern f32 gMiniGamePlayerDrainByLevel[];
extern f32 gMiniGameRivalDrainByLevel[];
extern void FieldMapKeptTablesLoad(s32);
extern TenantChr *ChrTenantFindById(s32);

void MiniGamePlayerUpdate(void);
void MiniGameRivalUpdate(void);
void MiniGamePullUpdate(void);
void MiniGameDrawMarks(void);
void MiniGameGaugesDraw(void);
void FieldBarSlideDraw(void);
void MiniGameRoundReset(void);
void MiniGameSetup(void);
f32 RandSpreadMiniGame(f32 range);
void MiniGameQuadDraw(FieldQuad *q);
void MiniGameSetScales(void);
void MiniGameSoundUpdate(void);

#define VEC_SUFFIX MiniGame
#include "field_vec_funcs.h"

#define OBJ_SUFFIX MiniGame
#include "field_obj_funcs.h"

void MiniGameStart(void) {
    if (gMiniGameState == MINI_GAME_OFF) {
        gMiniGameState = MINI_GAME_STARTED;
        gMiniGameLevel = ScriptVarRead(0, 0x13) & 7;
    }
}

/* runs the arm wrestling, and says who won */
s32 MiniGameUpdate(void) {
    FieldActor *member;
    f32 u;
    s32 i;
    s32 mask;

    switch (gMiniGameState) {
    case MINI_GAME_OFF:
        return;
    case MINI_GAME_STARTED:
        gMiniGameState = MINI_GAME_START_WAIT;
        break;
    case MINI_GAME_START_WAIT:
        gMiniGameTimer = 0;
        gMiniGameState = MINI_GAME_START_WAIT_2;
        break;
    case MINI_GAME_START_WAIT_2:
        if (gMiniGameTimer == 0) {
            gMiniGameState = MINI_GAME_SETUP;
        }
        break;
    case MINI_GAME_SETUP:
        MiniGameSetup();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        camField.lookAt[0] = 0.0f;
        camField.lookAt[1] = 100.0f;
        camField.lookAt[2] = 0.0f;
        camField.pitch = 0x71C;
        camField.yaw = 0x4000;
        camField.zoom = 1.55f;
        gMiniGameState = MINI_GAME_ROUND;
    case MINI_GAME_ROUND:
        MiniGameRoundReset();
        gMiniGameState = MINI_GAME_WIPE_IN;
    case MINI_GAME_WIPE_IN:
        GphWipeStart(WIPE_BARS, 0, 1);
        gMiniGameTimer = 30;
        gMiniGameState = MINI_GAME_WIPE_IN_WAIT;
        break;
    case MINI_GAME_WIPE_IN_WAIT:
        if (gMiniGameTimer == 0) {
            if (gMiniGameLevel == 0) {
                ScriptVarWrite(0, 0x13C, 1);
                gMiniGameState = MINI_GAME_SCRIPT;
            } else {
                gMiniGameState = MINI_GAME_ROUND_NUMBER;
            }
        }
        break;
    case MINI_GAME_ROUND_NUMBER:
        gMiniGameTimer = 60;
        gMiniGameState = MINI_GAME_ROUND_NUMBER_WAIT;
    case MINI_GAME_ROUND_NUMBER_WAIT:
        u = gMiniGameRound * 0.125;
        gMiniGameQuads[6].u0 = u + 0.5;
        gMiniGameQuads[6].u1 = u + 0.625;
        MiniGameQuadDraw(&gMiniGameQuads[5]);
        MiniGameQuadDraw(&gMiniGameQuads[6]);
        if (gMiniGameTimer == 0) {
            gMiniGameState = MINI_GAME_READY;
        }
        break;
    case MINI_GAME_READY:
        gFieldBarSlideFrame = 30;
        gMiniGameState = MINI_GAME_READY_WAIT;
    case MINI_GAME_READY_WAIT:
        gMiniGameQuads[8].u0 = 0.0f;
        gMiniGameQuads[8].u1 = 0.5f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
        FieldBarSlideDraw();
        if (gFieldBarSlideFrame == 0) {
            gMiniGameTimer = 15;
            gMiniGameState = MINI_GAME_LATE;
        }
        if (gFieldPad->held & PAD_TRIGGER_R && gFieldBarSlideFrame < 15) {
            gMiniGameStartTiming = -gFieldBarSlideFrame;
            gMiniGameState = MINI_GAME_GRIP;
        }
        break;
    case MINI_GAME_LATE:
        gMiniGameStartTiming = 15 - gMiniGameTimer;
        MiniGameSetScales();
        if (gMiniGameTimer == 0 || gFieldPad->held & PAD_TRIGGER_R) {
            gMiniGameState = MINI_GAME_GRIP;
        }
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        break;
    case MINI_GAME_GRIP:
        MiniGameSetScales();
        if (gMiniGameStartTiming == 0) {
            SndPlay(SndAlloc(0xDC0), 0xDC0);
        }
        gMiniGameState = MINI_GAME_PULL;
    case MINI_GAME_PULL:
        MiniGamePlayerUpdate();
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        gMiniGameClockFrames++;
        if (gMiniGameClockFrames == 30) {
            gMiniGameClockFrames = 0;
            gMiniGameClockSeconds++;
        }
        if (gMiniGameClockSeconds == 60) {
            gMiniGameClockSeconds = 0;
            gMiniGameClockMinutes++;
        }
        if (gMiniGameArm.lean >= 300.0f) {
            if (gMiniGameLevel == 0) {
                gMiniGameWins[0] = 2;
            } else {
                gMiniGameWins[0]++;
            }
            gMiniGameState = MINI_GAME_WON;
        } else if (gMiniGameArm.lean <= -300.0f) {
            gMiniGameWins[1]++;
            gMiniGameState = MINI_GAME_WON;
        }
        break;
    case MINI_GAME_WON:
        gMiniGameSoundCount = 5;
        SndFree(gMiniGameSound);
        gMiniGameTimer = 90;
        gMiniGameState = MINI_GAME_WON_WAIT;
    case MINI_GAME_WON_WAIT:
        if (gMiniGameArm.lean >= 300.0f) {
            gMiniGameQuads[7].u0 = 0.0f;
            gMiniGameQuads[7].u1 = 0.5f;
        } else {
            gMiniGameQuads[7].u0 = 0.5f;
            gMiniGameQuads[7].u1 = 1.0f;
        }
        MiniGameQuadDraw(&gMiniGameQuads[7]);
        if (gMiniGameWins[0] < 2 && gMiniGameWins[1] < 2) {
            if (gMiniGameTimer == 0 || gFieldPad->pressed & PAD_B) {
                gMiniGameRound++;
                GphWipeStart(WIPE_BARS, 0, 0);
                gMiniGameTimer = 30;
                gMiniGameState = MINI_GAME_WIPE_OUT_WAIT;
            }
        } else if (gMiniGameTimer == 0 || gFieldPad->pressed & PAD_B) {
            gMiniGameState = MINI_GAME_END;
        }
        break;
    case MINI_GAME_WIPE_OUT_WAIT:
        if (gMiniGameTimer == 0) {
            gMiniGameState = MINI_GAME_ROUND;
        }
        break;
    case MINI_GAME_END:
        GphWipeStart(WIPE_BARS, 0, 0);
        gMiniGameTimer = 30;
        gMiniGameState = MINI_GAME_END_WAIT;
        break;
    case MINI_GAME_END_WAIT:
        if (gMiniGameTimer == 0) {
            gMiniGameState = MINI_GAME_RESTORE;
        }
        break;
    case MINI_GAME_RESTORE:
        mask = ~ACTOR_SCRIPTED;
        gMiniGamePlayerActor->attr &= mask;
        ChrObjSetMotionNumber(gMiniGamePlayerActor->model, 1);
        ChrObjSetFlags(gMiniGamePlayerActor->model, CHR_MODEL_PLAYING, 1);
        gMiniGameRivalActor->flags &= mask;
        ChrObjSetMotionNumber(gMiniGameRivalActor->model, 1);
        ChrObjSetFlags(gMiniGameRivalActor->model, CHR_MODEL_PLAYING, 1);
        for (i = 0; i < 3; i++) {
            gMiniGamePlayerActor->model->pos[i] = gMiniGameSavedPositions[0][i];
            gMiniGameRivalActor->model->pos[i] = gMiniGameSavedPositions[1][i];
        }
        gMiniGamePlayerActor->direction = gMiniGameSavedAngles[0];
        gMiniGameRivalActor->dir = gMiniGameSavedAngles[1];
        if (gMiniGameLevel != 0) {
            for (i = 1; i < 4; i++) {
                member = PartyMemberGet(i);
                if (member != NULL) {
                    member->attr |= 1;
                }
            }
        }
        member = PartyGetMemberById(PARTY_ID_BIRD);
        if (member != NULL) {
            member->attr |= 1;
        }
        SndFree(gMiniGameSound);
        gMiniGameState = MINI_GAME_RESTORE_WAIT;
        break;
    case MINI_GAME_RESTORE_WAIT:
        gMiniGameState = MINI_GAME_RESULT;
        break;
    case MINI_GAME_RESULT:
        gMiniGameState = MINI_GAME_OFF;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0xCCC;
        camField.zoom = 1.0f;
        if (gMiniGameWins[0] > gMiniGameWins[1]) {
            ScriptVarWrite(0, 0x12, 2);
            gMiniGameResult = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            gMiniGameResult = 0;
        }
        break;
    case MINI_GAME_SCRIPT:
        if (ScriptVarRead(0, 0x13C) == 2) {
            gMiniGameScriptedDelay = 600;
            gMiniGameState = MINI_GAME_READY;
        }
        break;
    }
    if (gMiniGameTimer > 0) {
        gMiniGameTimer--;
    }
    if (gMiniGameGoTimer > 0) {
        gMiniGameGoTimer--;
        gMiniGameQuads[8].u0 = 0.5f;
        gMiniGameQuads[8].u1 = 1.0f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
    }
    if (gFieldBarSlideFrame > 0) {
        gFieldBarSlideFrame--;
        if (gFieldBarSlideFrame == 0) {
            gMiniGameGoTimer = 30;
            gMiniGameSoundCount = 1;
            SndPlay(gMiniGameSound, 0x6C2);
            SndSetVolume(gMiniGameSound, 0xF5, 0x64);
        }
    }
    if ((gMiniGameState >= MINI_GAME_ROUND && gMiniGameState < MINI_GAME_END) || gMiniGameState == MINI_GAME_SCRIPT) {
        MiniGameDrawMarks();
        MiniGameGaugesDraw();
        MiniGameSoundUpdate();
    }
    return gMiniGameResult;
}

/* the player's power: the trigger, and stamina won back by tapping A */
void MiniGamePlayerUpdate(void) {
    FieldPad *pad = pdGetPeripheral(0);

    if ((gFieldPad->pressed & PAD_A) && gMiniGamePlayer->stamina < 65535.0f) {
        gMiniGameBoostTimer = 6;
        gMiniGamePlayer->bonus += 6;
        if (gMiniGamePlayer->bonus > 100) {
            gMiniGamePlayer->bonus = 100;
        }
    }
    if (gMiniGameBoostTimer > 0 || gMiniGamePlayer->stamina <= 0.0f) {
        gMiniGameBoostTimer--;
        gMiniGamePlayer->goal = 0.0f;
    } else {
        gMiniGamePlayer->goal = pad->triggerR;
    }
}

/* the rival's power: one of four strengths of its level, changed now and then */
void MiniGameRivalUpdate(void) {
    f32 v;
    f32 r;

    if (gMiniGameRival->stamina <= 0.0f) {
        v = RandSpreadMiniGame(30.0f);
        gMiniGameRival->goal = gMiniGameRivalFinishValues[gMiniGameLevel] + v;
        return;
    }
    if (gMiniGameRivalPhaseTimer <= 0) {
        gMiniGameRivalPhaseTimer = (s32)RandSpreadMiniGame(60.0f) + 90;
        r = syRand() * (1.0f / 32768.0f);
        if (r < 0.2) {
            gMiniGameRivalPhase = 0;
        } else if (r < 0.5) {
            gMiniGameRivalPhase = 1;
        } else if (r < 0.8) {
            gMiniGameRivalPhase = 2;
        } else {
            gMiniGameRivalPhase = 3;
        }
    }
    gMiniGameRivalPhaseTimer--;
    v = RandSpreadMiniGame(30.0f);
    gMiniGameRival->goal = gMiniGameRivalPhaseValues[gMiniGameLevel][gMiniGameRivalPhase] + v;
}

/* moves both to their goals, tires them and leans the arms by the difference */
void MiniGamePullUpdate(void) {
    f32 pull[2];
    f32 value;
    f32 scale;
    s32 i;
    s8 state;

    if (gMiniGamePlayer->bonus > 0) {
        gMiniGamePlayer->bonus--;
        gMiniGamePlayer->stamina += gMiniGameRecoveryByLevel[gMiniGameLevel];
        if (gMiniGamePlayer->stamina > 65535.0f) {
            gMiniGamePlayer->stamina = 65535.0f;
            gMiniGameBoostTimer = 0;
            gMiniGamePlayer->bonus = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (gMiniGamePullers[i].power != gMiniGamePullers[i].goal) {
            value = fabsf(gMiniGamePullers[i].power - gMiniGamePullers[i].goal);
            if (value < 3.0f) {
                value = 1.0f;
            } else if (value < 8.0f) {
                value = 2.0f;
            } else if (value < 16.0f) {
                value = 3.0f;
            } else if (value < 32.0f) {
                value = 5.0f;
            } else if (value < 64.0f) {
                value = 9.0f;
            } else if (value < 96.0f) {
                value = 14.0f;
            } else if (value < 144.0f) {
                value = 20.0f;
            } else if (value < 245.0f) {
                value = 24.0f;
            } else {
                value = 30.0f;
            }
            if (gMiniGamePullers[i].power < gMiniGamePullers[i].goal) {
                gMiniGamePullers[i].power += value;
                if (gMiniGamePullers[i].power > gMiniGamePullers[i].goal) {
                    gMiniGamePullers[i].power = gMiniGamePullers[i].goal;
                }
            } else {
                gMiniGamePullers[i].power -= value;
                if (gMiniGamePullers[i].power < gMiniGamePullers[i].goal) {
                    gMiniGamePullers[i].power = gMiniGamePullers[i].goal;
                }
            }
        }
        value = gMiniGamePullers[i].power;
        if (value >= 255.0f) {
            scale = 4.0f;
        } else if (value > 250.0f) {
            scale = 1.0f;
        } else if (value > 240.0f) {
            scale = 1.3f;
        } else if (value > 220.0f) {
            scale = 1.5f;
        } else if (value > 200.0f) {
            scale = 1.4f;
        } else if (value > 160.0f) {
            scale = 1.3f;
        } else if (value > 120.0f) {
            scale = 1.2f;
        } else if (value > 100.0f) {
            scale = 1.0f;
        } else if (value > 80.0f) {
            scale = 0.9f;
        } else if (value > 60.0f) {
            scale = 0.7f;
        } else if (value > 40.0f) {
            scale = 0.5f;
        } else if (value > 20.0f) {
            scale = 0.3f;
        } else if (value > 0.0f) {
            scale = 0.1f;
        } else {
            scale = 0.0f;
        }
        value = gMiniGamePullers[i].stamina;
        if (value < 3000.0f) {
            scale *= 0.7f;
        } else if (value < 6000.0f) {
            scale *= 0.8f;
        } else if (value < 10000.0f) {
            scale *= 0.9f;
        }
        gMiniGamePullers[i].stamina -= gMiniGamePullers[i].power * gMiniGamePullers[i].drain * scale;
        if (gMiniGamePullers[i].stamina < 0.0f) {
            gMiniGamePullers[i].stamina = 0.0f;
        }
    }
    pull[0] = gMiniGamePlayer->power * gMiniGamePlayer->grip;
    pull[1] = gMiniGameRival->power * gMiniGameRival->grip;
    if (pull[0] != pull[1]) {
        value = fabsf(pull[0] - pull[1]);
        if (value < 40.0f) {
            value = 0.8f;
        } else if (value < 80.0f) {
            value = 0.9f;
        } else if (value < 120.0f) {
            value = 1.0f;
        } else if (value < 160.0f) {
            value = 1.2f;
        } else {
            value = 1.6f;
        }
        value *= gMiniGameArmBoost;
        if (gMiniGameArmBoost > 1.0f) {
            gMiniGameArmBoost -= 0.1f;
            if (gMiniGameArmBoost < 1.0f) {
                gMiniGameArmBoost = 1.0f;
            }
        }
        if (pull[0] > pull[1]) {
            gMiniGameArm.lean += value;
        } else {
            gMiniGameArm.lean -= value;
        }
    }
    if (gMiniGameArm.lean >= 300.0f) {
        gMiniGameArm.lean = 300.0f;
    } else if (gMiniGameArm.lean <= -300.0f) {
        gMiniGameArm.lean = -300.0f;
    }
    if (gMiniGameLevel == 0) {
        state = ScriptVarRead(0, 0x13C);
        if (state == 2) {
            if (gMiniGameScriptedDelay > 0) {
                gMiniGameScriptedDelay--;
            } else {
                gMiniGameArm.lean -= 10.0f;
                if (gMiniGameArm.lean < -250.0f) {
                    ScriptVarWrite(0, 0x13C, 3);
                }
            }
            if (gMiniGameArm.lean >= 250.0f) {
                gMiniGameArm.lean = 250.0f;
            } else if (gMiniGameArm.lean <= -250.0f) {
                gMiniGameArm.lean = -250.0f;
            }
        } else if (state < 6) {
            gMiniGameArm.lean = -250.0f + RandSpreadMiniGame(10.0f);
        } else {
            gMiniGameArm.lean += 10.0f;
        }
    }
    if (gMiniGamePlayer->grip < 1.0f) {
        gMiniGamePlayer->grip += 1.0f / 420.0f;
        if (gMiniGamePlayer->grip > 1.0f) {
            gMiniGamePlayer->grip = 1.0f;
        }
    }
    if (gMiniGameRival->grip < 1.0f) {
        gMiniGameRival->grip += 1.0f / 300.0f;
        if (gMiniGameRival->grip > 1.0f) {
            gMiniGameRival->grip = 1.0f;
        }
    }
    if (gMiniGameArm.lean >= 0.0f) {
        ChrObjSetMotionNumber(gMiniGamePlayerActor->model, CHR_MOTION_SECOND | 1);
        ChrObjSetMotionNumber(gMiniGameRivalActor->model, CHR_MOTION_SECOND | 2);
        scale = gMiniGameArm.lean * 0.1;
    } else {
        ChrObjSetMotionNumber(gMiniGamePlayerActor->model, CHR_MOTION_SECOND | 2);
        ChrObjSetMotionNumber(gMiniGameRivalActor->model, CHR_MOTION_SECOND | 1);
        scale = gMiniGameArm.lean * -0.1;
    }
    if (scale > 30.0f) {
        scale = 30.0f;
    }
    ChrObjSetMotionFrame(gMiniGamePlayerActor->model, scale);
    ChrObjSetMotionFrame(gMiniGameRivalActor->model, scale);
}

/* the names, and a mark for each round won */
void MiniGameDrawMarks(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MiniGameQuadDraw(&gMiniGameQuads[i]);
    }
    if (gMiniGameLevel != 0) {
        if (gMiniGameWins[0] > 0) {
            gMiniGameQuads[9].x = 177.0f;
            gMiniGameQuads[9].y = 340.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
        if (gMiniGameWins[0] >= 2) {
            gMiniGameQuads[9].x = 209.0f;
            MiniGameQuadDraw(&gMiniGameQuads[9]);
        }
    }
    if (gMiniGameWins[1] > 0) {
        gMiniGameQuads[9].x = 177.0f;
        gMiniGameQuads[9].y = 40.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
    if (gMiniGameWins[1] >= 2) {
        gMiniGameQuads[9].x = 209.0f;
        MiniGameQuadDraw(&gMiniGameQuads[9]);
    }
}

/* the frames, and the player's power, stamina and the rival's power */
void MiniGameGaugesDraw(void) {
    NJS_TEXTURE_VTX *quad;
    NJS_TEXTURE_VTX *quads;
    u32 i;
    f32 width;

    quads = gMiniGameGaugeFrameVerts;
    for (i = 0; i < 3; i++) {
        f32 *y = &gMiniGameGaugeFrameTops[i];

        quad = quads;
        do {
            quad[0].y = quad[2].y = *y;
            quad[3].y = quad[1].y = *y + 32.0f;
            njDrawTexture(quad, 4, 100, 1);
            quad += 4;
        } while (quad < &quads[12]);
    }
    width = gMiniGamePlayer->power * gMiniGamePlayer->grip * 2.2745099f;
    gFieldBarSlideVerts[6].x = width + 30.0f;
    gFieldBarSlideVerts[7].x = width + 30.0f;
    njDrawPolygon(&gFieldBarSlideVerts[4], 4, 1);
    width = gMiniGamePlayer->stamina * 0.0088502327f;
    gFieldBarSlideVerts[10].x = width + 30.0f;
    gFieldBarSlideVerts[11].x = width + 30.0f;
    njDrawPolygon(&gFieldBarSlideVerts[8], 4, 1);
    width = gMiniGameRival->power * gMiniGameRival->grip * 2.2745099f;
    gFieldBarSlideVerts[14].x = width + 30.0f;
    gFieldBarSlideVerts[15].x = width + 30.0f;
    njDrawPolygon(&gFieldBarSlideVerts[12], 4, 1);
}

/* the two bars that run together as a round begins */
void FieldBarSlideDraw(void) {
    NJS_POLYGON_VTX *v;
    f32 t;
    f32 x;
    s32 alpha;
    s32 color;
    f32 offset;
    if (gFieldBarSlideFrame < 31) {
        t = gFieldBarSlideFrame;
        v = gFieldBarSlideVerts;
        offset = 319.0f - (t * 10.0f);
        x = offset;
        v[2].x = x;
        v[3].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(t * 10.0f) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha << 8;
        offset = t * (-10.0f);
        color -= alpha << 16;
        v[2].col = color;
        v[3].col = color;
        x = 319.0f - offset;
        v[22].x = x;
        v[23].x = x;
        alpha = __fixunssfsi(__builtin_fabsf(offset) * 0.8f);
        if (((u32) alpha) >= 0x100) {
            alpha = 0xFF;
        }
        color = 0x7FFFFFFF;
        color -= alpha;
        color -= alpha << 8;
        v[22].col = color;
        v[23].col = color;
        SLOT_AS_INT(njDrawPolygon)(v, 4, 1);
        SLOT_AS_INT(njDrawPolygon)(&v[20], 4, 1);
    }
}

/* both rested, the arms upright */
void MiniGameRoundReset(void) {
    f32 frame;

    gMiniGameArm.lean = 0.0f;
    gMiniGameArmBoost = 6.0f;
    gMiniGamePlayer->stamina = 65535.0f;
    gMiniGamePlayer->goal = 0.0f;
    gMiniGamePlayer->power = 0.0f;
    gMiniGameSoundCount = 0;
    gMiniGameSoundDelay = 0;
    gMiniGameFallSoundDone = 0;
    gMiniGameEmptySoundDone = 0;
    gMiniGameSoundTimer = 0;
    gFieldBarSlideFrame = 0;
    gMiniGameGoTimer = 0;
    gMiniGameBoostTimer = 0;
    gMiniGameClockMinutes = 0;
    gMiniGameClockSeconds = 0;
    gMiniGameClockFrames = 0;
    gMiniGameStartTiming = 0;
    gMiniGamePlayer->bonus = 0;
    frame = gMiniGameArm.lean;
    ChrObjSetMotionFrame(gMiniGamePlayerActor->model, frame);
    gMiniGameRival->stamina = 65535.0f;
    gMiniGameRival->goal = frame;
    gMiniGameRival->power = frame;
    gMiniGameRival->bonus = 0;
    ChrObjSetMotionFrame(gMiniGameRivalActor->model, frame);
    gMiniGameSound = SndAlloc(0x6C2);
}

/* takes the two from the field and sits them down */
void MiniGameSetup(void) {
    FieldActor *actor;
    s32 i;

    gMiniGamePlayer = &gMiniGamePullers[0];
    gMiniGameRival = &gMiniGamePullers[1];
    gMiniGameResult = -1;
    gMiniGameRound = 0;
    gMiniGameWins[1] = gMiniGameWins[0] = 0;
    gMiniGamePlayer->drain = gMiniGamePlayerDrainByLevel[gMiniGameLevel];
    gMiniGameRival->drain = gMiniGameRivalDrainByLevel[gMiniGameLevel];
    gMiniGameRivalPhase = 2;
    gMiniGameRivalPhaseTimer = 30;
    FieldMapKeptTablesLoad(1);

    gMiniGamePlayerActor = PartyGetMemberById(1);
    gMiniGamePlayerActor->attr |= ACTOR_SCRIPTED;
    ChrObjSetMotionNumber(gMiniGamePlayerActor->model, CHR_MOTION_SECOND | 1);
    ChrObjSetFlags(gMiniGamePlayerActor->model, CHR_MODEL_MOTION, 1);
    ChrObjSetFlags(gMiniGamePlayerActor->model, CHR_MODEL_PLAYING, 0);
    ChrObjSetMotionFrame(gMiniGamePlayerActor->model, 0.0f);
    gMiniGameBystander = PartyGetMemberById(2);
    gMiniGameRivalActor = ChrTenantFindById(0x65);
    gMiniGameRivalActor->flags |= ACTOR_SCRIPTED;
    ChrObjSetMotionNumber(gMiniGameRivalActor->model, CHR_MOTION_SECOND | 1);
    ChrObjSetFlags(gMiniGameRivalActor->model, CHR_MODEL_MOTION, 1);
    ChrObjSetFlags(gMiniGameRivalActor->model, CHR_MODEL_PLAYING, 0);
    ChrObjSetMotionFrame(gMiniGameRivalActor->model, 0.0f);
    for (i = 0; i < 3; i++) {
        gMiniGameSavedPositions[0][i] = gMiniGamePlayerActor->model->pos[i];
        gMiniGameSavedPositions[1][i] = gMiniGameRivalActor->model->pos[i];
    }
    gMiniGameSavedAngles[0] = gMiniGamePlayerActor->direction;
    gMiniGameSavedAngles[1] = gMiniGameRivalActor->dir;
    if (gMiniGameLevel != 0) {
        for (i = 1; i < 4; i++) {
            actor = PartyMemberGet(i);
            if (actor != NULL) {
                actor->attr ^= 1;
            }
        }
    }
    gMiniGamePlayerActor->model->pos[0] = 0.0f;
    gMiniGamePlayerActor->model->pos[1] = 0.0f;
    gMiniGamePlayerActor->model->pos[2] = 60.0f;
    gMiniGamePlayerActor->direction = 0;
    gMiniGameRivalActor->model->pos[0] = 0.0f;
    gMiniGameRivalActor->model->pos[1] = 0.0f;
    gMiniGameRivalActor->model->pos[2] = -60.0f;
    gMiniGameRivalActor->dir = 0x8000;
    if (gMiniGameLevel == 0) {
        gMiniGameBystander->model->pos[0] = -190.0f;
        gMiniGameBystander->model->pos[1] = 0.0f;
        gMiniGameBystander->model->pos[2] = 130.0f;
        gMiniGameBystander->direction = -0x2AAA;
    }
    actor = PartyGetMemberById(PARTY_ID_BIRD);
    if (actor != NULL) {
        actor->attr &= ~1;
    }
}

/* a random number up to range either way */
f32 RandSpreadMiniGame(f32 range) {
    return (syRand() * (1.0f / 32768.0f) - 0.5f) * (2.0f * range);
}

f32 RandScaleMiniGame(f32 range) {
    return syRand() * (1.0f / 32768.0f) * range;
}

void MiniGameQuadDraw(FieldQuad *q) {
    NJS_TEXTURE_VTX v[4];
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
    v[0].color.color = color;
    v[1].x = x;
    v[1].y = y1;
    v[1].z = z;
    v[1].u = u0;
    v[1].v = v1;
    v[1].color.color = color;
    v[2].x = x + q->w;
    v[2].y = y;
    v[2].z = z;
    v[2].u = u1;
    v[2].v = v0;
    v[2].color.color = color;
    v[3].x = x + q->w;
    v[3].y = y1;
    v[3].z = z;
    v[3].u = u1;
    v[3].v = v1;
    v[3].color.color = color;
    njDrawTexture(v, 4, 0x64, 1);
}

/* each one's grip, by how many frames from the bars' meeting the trigger was pulled */
void MiniGameSetScales(void) {
    s32 step = abs(gMiniGameStartTiming - 2);

    if (step >= 7) {
        gMiniGamePlayer->grip = 0.5f;
        gMiniGameRival->grip = 1.0f;
    } else {
        switch (step) {
        case 6:
            gMiniGamePlayer->grip = 0.6f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 5:
            gMiniGamePlayer->grip = 0.7f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 4:
            gMiniGamePlayer->grip = 0.8f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 3:
            gMiniGamePlayer->grip = 0.9f;
            gMiniGameRival->grip = 1.0f;
            break;
        case 2:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.9f;
            break;
        case 1:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.7f;
            break;
        case 0:
            gMiniGamePlayer->grip = 1.0f;
            gMiniGameRival->grip = 0.5f;
            break;
        }
    }
}

/* the cheers: at a round's start and end, when the player is about to lose, is worn out or pulls hard */
void MiniGameSoundUpdate(void) {
    if (gMiniGameSoundCount > 0) {
        if (gMiniGameSoundDelay == 0) {
            SndPlay(SndAlloc(0xDBF), 0xDBF);
            if (--gMiniGameSoundCount > 0) {
                gMiniGameSoundDelay = 7;
            }
        } else {
            gMiniGameSoundDelay--;
        }
    }
    if (gMiniGameState == MINI_GAME_PULL) {
        if (gMiniGameFallSoundDone == 0 && gMiniGameArm.lean < -200.0f) {
            SndPlay(SndAlloc(0xDC1), 0xDC1);
            gMiniGameFallSoundDone = 1;
        }
        if (gMiniGameEmptySoundDone == 0 && gMiniGamePlayer->stamina < 1.0f) {
            SndPlay(SndAlloc(0xDC2), 0xDC2);
            gMiniGameEmptySoundDone = 1;
        }
        if (240.0f < gMiniGamePlayer->power) {
            if (++gMiniGameSoundTimer > 60) {
                SndPlay(SndAlloc(0xDC3), 0xDC3);
                gMiniGameSoundTimer = -90;
            }
        } else if (gMiniGameSoundTimer > 0) {
            gMiniGameSoundTimer--;
        } else if (gMiniGameSoundTimer < 0) {
            gMiniGameSoundTimer++;
        }
    }
}
