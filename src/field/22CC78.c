#include "common.h"

typedef struct {
    f32 stamina;
    f32 power;
    f32 drain;
    f32 grip;
    s32 bonus;
    f32 goal;
} Puller;

typedef struct {
    u8 pad0[0xC];
    void *chr;
    u8 pad10[0x14];
    void *model;
} MiniActor;

extern f32 gMiniGameRecoveryByLevel[];
extern s16 gMiniGameLevel;
extern s16 gMiniGameBoostTimer;
extern f32 gMiniGameArm;
extern f32 gMiniGameArmBoost;
extern s16 gMiniGameScriptedDelay;
extern Puller gMiniGamePullers[2];
extern Puller *gMiniGamePlayer;
extern Puller *gMiniGameRival;
extern MiniActor *gMiniGamePlayerActor;
extern MiniActor *gMiniGameRivalActor;

extern u32 ScriptVarRead(s32, s32);
extern void ScriptVarWrite(s32, s32, s32);
extern void ChrObjSetMotionNumberMiniGame(void *, s32);
extern void ChrObjSetMotionFrameMiniGame(void *, f32);
extern f32 RandSpreadMiniGame(f32);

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
            gMiniGameArm += value;
        } else {
            gMiniGameArm -= value;
        }
    }
    if (gMiniGameArm >= 300.0f) {
        gMiniGameArm = 300.0f;
    } else if (gMiniGameArm <= -300.0f) {
        gMiniGameArm = -300.0f;
    }
    if (gMiniGameLevel == 0) {
        state = ScriptVarRead(0, 0x13C);
        if (state == 2) {
            if (gMiniGameScriptedDelay > 0) {
                gMiniGameScriptedDelay--;
            } else {
                gMiniGameArm -= 10.0f;
                if (gMiniGameArm < -250.0f) {
                    ScriptVarWrite(0, 0x13C, 3);
                }
            }
            if (gMiniGameArm >= 250.0f) {
                gMiniGameArm = 250.0f;
            } else if (gMiniGameArm <= -250.0f) {
                gMiniGameArm = -250.0f;
            }
        } else if (state < 6) {
            gMiniGameArm = -250.0f + RandSpreadMiniGame(10.0f);
        } else {
            gMiniGameArm += 10.0f;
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
    if (gMiniGameArm >= 0.0f) {
        ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x81);
        ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->chr, 0x82);
        scale = gMiniGameArm * 0.1;
    } else {
        ChrObjSetMotionNumberMiniGame(gMiniGamePlayerActor->model, 0x82);
        ChrObjSetMotionNumberMiniGame(gMiniGameRivalActor->chr, 0x81);
        scale = gMiniGameArm * -0.1;
    }
    if (scale > 30.0f) {
        scale = 30.0f;
    }
    ChrObjSetMotionFrameMiniGame(gMiniGamePlayerActor->model, scale);
    ChrObjSetMotionFrameMiniGame(gMiniGameRivalActor->chr, scale);
}
