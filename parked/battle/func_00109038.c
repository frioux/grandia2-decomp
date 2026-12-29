/* Parked: score 75. The battle frame loop; the first wait loop is not aligned as on the disc. With WaitVsync()
 * in both arms it is aligned (125), but the loop pass hoists a copy of the address there: on the disc something
 * stands between that loop's start note and its label, as gcse puts it in the other arm (docs/levers.md). */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;           /* +0x8 */
    u32 unkC;
    u32 pressed;        /* +0x10 */
    u32 released;
    u32 unk18[7];
} Pad;

typedef struct Movie Movie;

typedef struct {
    u8 pad0[0x28];
    void (*pause)(Movie *, s32);
} MovieFuncs;

struct Movie {
    MovieFuncs *funcs;
};

extern s32 btlMovieReady;
extern s32 btlPauseState;          /* 0 running, 1 one frame, 2 paused */
extern volatile u32 btlFlags;
extern volatile s32 btlElapsedVblanks; /* display frames gone by since the last one */
extern f32 btlStepsToRun;          /* steps still to run */
extern Pad btlPads[2];
extern s32 btlSlowCounter;
extern s32 btlSlowSkip;
extern s32 btlSlowTimer;
extern s32 btlFrameCount;
extern s32 btlAbortStatus;
extern s32 btlStartMode;
extern void *btlReadFile;
extern Movie *btlMoviePlayer;
extern u8 btlOptions[];

extern void BtlMovieUpdate(void);
extern void BtlCamUpdate(void);
extern void EnvLightUpdate(void);
extern void TutorialUpdate(void);
extern void BtlUnitSpheresClear(void);
extern void BtlUpdate(void);
extern void FxTraceUpdate(void);
extern void EffectUpdate(void);
extern void func_0012B4E0(void);
extern void FxHitUpdate(void);
extern void BtlSparksUpdate(void);
extern void PtclBtlDustUpdate(void);
extern void BtlDropObjsUpdate(void);
extern void BtlCmdMenuUpdate(void);
extern void BtlMenuUpdate(void);
extern void BtlHudUpdate(void);
extern void BtlFadeUpdate(void);
extern void SoundUpdate(void);
extern void BtlDraw(void);
extern void FxTraceDraw(void);
extern void ScreenEffectDraw(void);
extern void EnvStageDraw(void);
extern void PtclBtlDustDraw(void);
extern void BtlDropObjsDraw(void);
extern void FxHitDraw(void);
extern void BtlSparksDraw(void);
extern void EnvSkyDraw(void);
extern void EnvFlareDraw(void);
extern void BtlScreenFxDraw(void);
extern void CommandWheelDraw(void);
extern void BtlMenuDraw(void);
extern void BtlHudDraw(void);
extern void BtlFadeDraw(void);
extern void SoundListenerFromCamera(void);
extern void DbgBtlMenuUpdate(void);
extern void TutorialDraw(void);
extern void func_00144880(void);
extern void BtlExit(void);
extern void BtlMovieExit(void);
extern void BattlePoolFreeAll(void);
extern void BtlLoad(void);
extern void BtlForceVictory(void);

/* One frame of the battle: runs the logic once for each display frame that has
 * passed, then draws, then handles leaving and pausing. Returns -1 once the
 * battle is over. */
/* Spins until a display frame has gone by (matching quirk, the test is written twice). */
static inline void WaitVsync(void) {
    if (btlElapsedVblanks <= 0) {
        do {
        } while (btlElapsedVblanks <= 0);
    }
}

s32 BtlMainLoop(void) {
    ((void (*)(void)) *(s32 *)sdUpdateSlot)();
    if (btlMovieReady != 0) {
        BtlMovieUpdate();
    }
    if (btlPauseState != 2) {
        if (btlFlags & 0x40000) {
            btlStepsToRun += btlElapsedVblanks;
        } else {
            btlStepsToRun += 1.0f;
        }
    } else {
        btlStepsToRun = 1.0f;
    }
    btlPads[0] = *((Pad * (*)(s32)) *(s32 *)padGetPeripheralSlot)(1);
    btlPads[1] = *((Pad * (*)(s32)) *(s32 *)pdGetPeripheralSlot)(6);
    while (btlStepsToRun > 0.0f) {
        BtlCamUpdate();
        EnvLightUpdate();
        if (btlPauseState != 2) {
            TutorialUpdate();
            if (btlSlowCounter <= 0) {
                BtlUnitSpheresClear();
                BtlUpdate();
                FxTraceUpdate();
                EffectUpdate();
                func_0012B4E0();
                FxHitUpdate();
                BtlSparksUpdate();
                PtclBtlDustUpdate();
                BtlDropObjsUpdate();
                btlSlowCounter = btlSlowSkip;
            } else {
                btlSlowCounter--;
            }
            BtlCmdMenuUpdate();
            BtlMenuUpdate();
            BtlHudUpdate();
            BtlFadeUpdate();
            SoundUpdate();
            btlFrameCount++;
            if (btlSlowTimer > 0) {
                if (--btlSlowTimer <= 0) {
                    btlSlowTimer = 0;
                    btlSlowSkip = 0;
                    btlSlowCounter = 0;
                }
            }
        }
        btlPads[1].released = 0;
        btlPads[1].pressed = 0;
        btlPads[0].released = 0;
        btlPads[0].pressed = 0;
        btlStepsToRun -= 1.0f;
    }
    if (btlPauseState != 2) {
        btlFrameCount--;
    }
    btlElapsedVblanks = 0;
    {
        Pad *pad = ((Pad * (*)(s32)) *(s32 *)padGetPeripheralSlot)(1);

        btlPads[0].pressed = pad->pressed;
        btlPads[0].released = pad->released;
        pad = ((Pad * (*)(s32)) *(s32 *)pdGetPeripheralSlot)(6);
        btlPads[1].pressed = pad->pressed;
        btlPads[1].released = pad->released;
    }
    ((void (*)(void)) *(s32 *)njFogEnableSlot)();
    ((void (*)(s32)) *(s32 *)njTextureFilterModeSlot)(1);
    BtlDraw();
    FxTraceDraw();
    ScreenEffectDraw();
    EnvStageDraw();
    PtclBtlDustDraw();
    BtlDropObjsDraw();
    ((void (*)(void)) *(s32 *)njFogDisableSlot)();
    FxHitDraw();
    BtlSparksDraw();
    EnvSkyDraw();
    EnvFlareDraw();
    BtlScreenFxDraw();
    ((void (*)(s32)) *(s32 *)njTextureFilterModeSlot)(0);
    CommandWheelDraw();
    BtlMenuDraw();
    BtlHudDraw();
    BtlFadeDraw();
    SoundListenerFromCamera();
    DbgBtlMenuUpdate();
    TutorialDraw();
    if (btlAbortStatus == 0) {
        func_00144880();
    }
    if (btlAbortStatus < 0) {
        return -1;
    }
    if (btlAbortStatus != 0 || ((btlOptions[0x53D] & 0x80) && (btlPads[1].held & 0x30000) == 0x30000 && (btlPads[1].pressed & 8))) {
        if (btlStartMode == 1) {
            ((void (*)(void *)) *(s32 *)afsCloseSlot)(btlReadFile);
            BtlExit();
            return -1;
        }
        ((void (*)(s32)) *(s32 *)sdStopSlot)(0x7E);
        ((void (*)(void *)) *(s32 *)afsCloseSlot)(btlReadFile);
        BtlMovieExit();
        ((void (*)(void)) *(s32 *)njReleaseTextureAllSlot)();
        BattlePoolFreeAll();
        ((void (*)(void)) *(s32 *)func_0025E270Slot)();
        ((void (*)(s32)) *(s32 *)func_0025E2A0Slot)(3);
        ((void (*)(s32, s32, s32)) *(s32 *)njInitPrintSlot)(0, 0, 0);
        ((void (*)(s32)) *(s32 *)njPrintSizeSlot)(0xE);
        BtlLoad();
        {
            s32 result = -1;

            if (btlAbortStatus >= 0) {
                result = 0;
            }
            return result;
        }
    }
    if ((btlPads[1].pressed & 8) && (btlOptions[0x53D] & 0x80)) {
        if (btlPauseState == 0) {
            btlPauseState = 1;
        } else {
            btlPauseState = 0;
            if (btlMoviePlayer != NULL) {
                btlMoviePlayer->funcs->pause(btlMoviePlayer, 0);
            }
        }
    } else if (btlPauseState != 0) {
        if (btlMoviePlayer != NULL && btlPauseState == 1) {
            btlMoviePlayer->funcs->pause(btlMoviePlayer, 1);
        }
        btlPauseState = 2;
        if (btlPads[1].pressed & 0x200) {
            btlPauseState = 1;
        }
        if ((btlPads[1].held & 6) == 6) {
            BtlForceVictory();
        }
    }
    if (btlPauseState != 2) {
        btlFrameCount++;
    }
    if (btlMovieReady == 0) {
        if (btlFlags & 0x200000) {
            if (btlElapsedVblanks <= 0) {
            wait:
                if (btlElapsedVblanks <= 0) {
                    goto wait;
                }
            }
        }
    } else {
        WaitVsync();
    }
    if (btlFlags & 0x20000) {
        return ((s32 (*)(void)) *(s32 *)func_0025E1F0_2Slot)();
    }
    return 0;
}
