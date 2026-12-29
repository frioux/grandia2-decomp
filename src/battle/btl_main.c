/* The battle's main loop, set up and loading, and exit. */
#include "common.h"
#include "slots.h"
#include "btl_handoff.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} __attribute__((aligned(4))) FogColor;

typedef struct {
    u8 data[0x30];
} BlankImage;

typedef struct {
    s32 image;
    s32 unk4;
} BlankTexture;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} ConstantColour;

typedef struct {
    f32 unk0;
    s32 unk4;
    s32 unk8;
} Unk1656D0;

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

extern s32 btlStartMode;
extern BtlHandoff *btlHandoff;
extern s32 btlAbortStatus;
extern char btlStartMessage[];
extern s32 D_16C300;
extern s32 D_16C304;
extern s32 btlStartTextureCalc0;
extern s32 btlStartTextureCalc1;
extern void BtlGccMain(void);
extern void BtlFreeMemory(void);
extern void *btlTextureMemory;
extern void *btlEggSpells;
extern void *btlChrSkills;
extern void *btlWorkBuffer;
extern volatile s32 btlVblankCount;
extern s32 btlFogPending;
extern void *btlMatrixStack;
extern void *btl3dWork;
extern void *btlNodeShapeBuffer;
extern char btlDataDirName[];
extern void BtlGraphicsInit(void);
extern void ExportTableInit(void);
extern void BtlFileReadBeginStub(void);
extern void BtlSetupLoad(void);
extern volatile s32 btlElapsedVblanks;
extern s32 btlFogTable[];
extern FogColor btlFogRgb;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern f32 btlFogBrightness;
extern f32 btlCameraShotDistance;
extern f32 BtlCamFovScale(void);
extern s32 btlScreenTexName;
extern s32 btlScreenTexList;
extern s32 gSpecialBattle;
extern u8 btlSaveStatus[];
extern u8 btlStageSetup[];
extern s32 btlMovieReady;
extern s32 btlRageDisabled;
extern s32 btlSlowSkip;
extern s32 btlSlowTimer;
extern s32 btlSlowCounter;
extern s32 btlPauseState;
extern s32 btlPhase;
extern s32 btlPhaseStep;
extern s32 btlFrameCount;
extern s32 btlVictoryVariant;
extern f32 btlChar3GaugeStart;
extern Unk1656D0 btlChar3Gauge;
extern f32 btlStepsToRun;
extern void BattlePoolInit(void);
extern void BtlFileInit(void);
extern void BtlPartyRecordsInit(void);
extern void BtlEnemyRecordsInit(void);
extern void EnvStageLoad(void);
extern void SoundLoadBanks(void);
extern void BattleLoad(void);
extern void BtlCamInit(void);
extern void EnvLightReset(void);
extern void EnvFlareInit(void);
extern void EnvShadowInit(void);
extern void BtlUnitsInit(void);
extern void FxTraceColoursInit(void);
extern void EffectInit(void);
extern void BtlTargetMenuInit(void);
extern void FxHitInit(void);
extern void BtlSparksInit(void);
extern void PtclBtlDustInit(void);
extern void BtlMenuInit(void);
extern void IpInit(void);
extern void BtlScreenFxInit(void);
extern void BtlFadeInit(void);
extern void UnitPartsInit(void);
extern void TutorialLoad(void);
extern void BtlSpoilsRoll(void);
extern void FxUnitInit(void);
extern void BtlResultInit(void);
extern void BtlResultsStore();
extern void SoundShutdownPrepare();
extern void BtlScreenFxRelease();
extern void FxHitRelease();
extern void EnvFlareRelease();
extern void EnvShadowRelease();
extern void EnvStageRelease();
extern void PtclBtlDustRelease();
extern void BtlDropModelsRelease();
extern void BtlTargetMenuRelease();
extern void BtlMenuExit();
extern void BtlModelsRelease();
extern void TutorialRelease();
extern void UnitEffectAssetsRelease();
extern u8 btlSkipResultsFlag;
/* 0 running, 1 one frame, 2 paused */
extern volatile u32 btlFlags;
/* steps still to run */
extern Pad btlPads[2];
extern void *btlReadFile;
extern Movie *btlMoviePlayer;
extern void BtlMovieUpdate(void);
extern void BtlCamUpdate(void);
extern void EnvLightUpdate(void);
extern void TutorialUpdate(void);
extern void BtlUnitSpheresClear(void);
extern void BtlUpdate(void);
extern void FxTraceUpdate(void);
extern void EffectUpdate(void);
extern void EnvStageUpdate(void);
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
extern void BtlMovieExit(void);
extern void BattlePoolFreeAll(void);
extern void BtlForceVictory(void);

s32 BtlMainLoop(void);
void BtlSystemInit(void);
void BtlVblankHandler(void);
void BtlFogApply(void);
void BtlLoad(void);

s32 BtlMain(s32 mode, BtlHandoff *arg) {
    s32 width;
    s32 height;
    BtlGccMain();
    scePrintf(btlStartMessage);
    btlStartMode = mode;
    btlHandoff = arg;
    if (mode == 1) {
        arg->result = 0;
        ((void (*)(s32 *, s32 *)) *(s32 *)syMallocStatSlot)(&D_16C300, &D_16C304);
        btlStartTextureCalc0 = njCalcTexture(0);
        btlStartTextureCalc1 = njCalcTexture(1);
    }
    BtlSystemInit();
    if (btlAbortStatus >= 0) {
        while (BtlMainLoop() >= 0) {
            vmsLcdUpdateBoot();
            njWaitVSync();
        }
    }
    BtlFreeMemory();
    if ((btlStartMode == 1) && (btlHandoff->result < 2)) {
        syMallocStat(&width, &height);
        njCalcTexture(0);
        njCalcTexture(1);
        width += 0xFFDFFFE0;
        height += 0xFFDFFFE0;
    }
    return 3;
}

void BtlSystemInit(void) {
    if (btlStartMode == 0) {
        njStopDisplay();
        btl3dWork = (s32 *)memAlloc(0x100000);
        ((void (*)(void *, s32))*(s32 *)njInit3DSlot)(btl3dWork, 0x4000);
        btlTextureMemory = (s32 *)memAlloc(0x4400);
        njInitTexture(btlTextureMemory, 0x100);
        ((void (*)(s32, s32))*(s32 *)func_0025E278_2Slot)(0x100, 6);
        BtlGraphicsInit();
    }
    btlMatrixStack = (s32 *)memAlloc(0x2000);
    njInitMatrix(btlMatrixStack, 0x80, 0);
    btlNodeShapeBuffer = (s32 *)memAlloc(0x1800);
    ((void (*)(void *))*(s32 *)njCnkSetMorphVerticesSlot)(btlNodeShapeBuffer);
    if (btlStartMode == 0) {
        btlChrSkills = (s32 *)memAlloc(0x150);
        btlEggSpells = (s32 *)memAlloc(0x318);
    }
    btlVblankCount = 0;
    njSetVSyncFunction(BtlVblankHandler);
    btlFogPending = 0;
    thSetDrawFrameCallback(BtlFogApply);
    ((void (*)(s32, s32))*(s32 *)func_002510C0_4Slot)(0x1E, 0xC);
    ExportTableInit();
    btlAbortStatus = 0;
    BtlFileReadBeginStub();
    if (btlAbortStatus < 0) {
        btlAbortStatus = -2;
        return;
    }
    gdFsChangeDir(btlDataDirName);
    btlWorkBuffer = 0;
    BtlSetupLoad();
    if (btlAbortStatus < 0) {
        btlAbortStatus = -2;
        return;
    }
    BtlLoad();
}

void BtlVblankHandler(void) {
    btlVblankCount += 1;
    btlElapsedVblanks += 1;
}

void BtlFogApply(void) {
    FogColor color;
    f32 scale;
    f32 x;
    s32 *buffer;

    if (btlFogPending != 0) {
        if (btlFogPending == 2) {
            scale = btlFogBrightness;
            color.a = 0xFF;
            color.b = btlFogRgb.b * scale;
            color.g = btlFogRgb.g * scale;
            color.r = btlFogRgb.r * scale;
            (*(void (**)(FogColor))njSetFogColorSlot)(color);
        } else {
            (*(void (**)(FogColor))njSetFogColorSlot)(btlFogRgb);
            if (btlFogPending == 3) {
                buffer = btlFogTable;
                x = btlFogNear * BtlCamFovScale();
                scale = BtlCamFovScale();
                njGenerateFogTable3(buffer, x, btlFogFar - btlCameraShotDistance + btlCameraShotDistance * scale);
            }
        }
        njSetFogTable(btlFogTable);
        btlFogPending = 0;
    }
}

void BtlTexCreateBlank(s32 data, BlankTexture *texture, s32 width, s32 height, s32 id) {
    BlankImage image;
    s32 *buffer;
    buffer = (s32 *)memAlloc((width * height) * 2);
    *buffer = 0;
    ((void (*)(void *, s32 *, s32, s32, s32)) *(s32 *)njSetTextureInfoSlot)(&image, buffer, 0x902, width, height);
    texture->image = data;
    texture->unk4 = 1;
    ((void (*)(s32, void *, s32, s32)) *(s32 *)njSetTextureNameSlot)(data, &image, id + 0x110, 0x40800000);
    njLoadTexture(texture);
    memFree(buffer);
    NO_TAIL_CALL();
}

void BtlScreenTexCreate(void) {
    njCalcTexture(1);
    BtlTexCreateBlank(&btlScreenTexName, &btlScreenTexList, 0x200, 0x200, 0);
}

void BtlScreenTexRelease(void) {
    if (btlStartMode != 0) {
        njReleaseTexture(&btlScreenTexList);
    }
}

void BtlLoad(void) {
    ConstantColour color;
    s32 width;
    s32 height;
    s32 i;
    u8 *p;
    btlFogPending = 0;
    if (btlStartMode != 0) {
        BtlScreenTexCreate();
    }
    BattlePoolInit();
    BtlFileInit();
    if (btlStartMode == 0) {
        void *spare;
        syMallocStat(&width, &height);
        spare = (s32 *)memAlloc(height + 0xFFDFFFE0);
        btlWorkBuffer = (s32 *)memAlloc(0x200000);
        memFree(spare);
    } else {
        btlWorkBuffer = btlHandoff->buffer;
        btlHandoff->buffer = (void *) 0;
    }
    njControl3D(0x100);
    njSetConstantAttr(0xFFFFFFFF, 0);
    color.r = (color.g = (color.b = (color.a = 1.0f)));
    njSetConstantMaterial(&color);
    ((void (*)(s32)) (*(s32 *)njSuperSampleModeSlot))(0);
    ((void (*)(s32)) (*(s32 *)njTextureFilterModeSlot))(0);
    ((void (*)(s32)) (*(s32 *)njTextureClampSlot))(3);
    CamFollowRequest(0x80);
    njSetBorderColor(0);
    njSetBackColor(0, 0, 0);
    gSpecialBattle = 0;
    if (btlStartMode != 0) {
        if (btlSaveStatus[0x53F] & 1) {
            switch (btlSaveStatus[0x544]) {
                case 1:
                    gSpecialBattle = 101;
                    break;
                case 2:
                    gSpecialBattle = 102;
                    break;
                case 3:
                    gSpecialBattle = 103;
                    break;
                case 5:
                    gSpecialBattle = 104;
                    break;
                default:
                    gSpecialBattle = 105;
                    break;
            }
            btlStageSetup[0x10] = 1;
            btlStageSetup[0x11] = 0;
            btlStageSetup[0x12] = 0;
            btlStageSetup[0x13] = 0;
        }
    } else {
        if ((btlStageSetup[0x14] >= 31) && (btlStageSetup[0x14] <= 35)) {
            gSpecialBattle = btlStageSetup[0x14] + 70;
            p = &btlStageSetup[0x14];
            for (i = 0; i < 8; i++, p++) {
                if ((*p) != 0) {
                    *p = 0x1B;
                }
            }
        }
    }
    btlMovieReady = 0;
    BtlPartyRecordsInit();
    BtlEnemyRecordsInit();
    if (btlStartMode != 0) {
        EnvStageLoad();
        if (btlAbortStatus < 0) {
            return;
        }
    }
    SoundLoadBanks();
    if (btlAbortStatus < 0) {
        return;
    }
    BattleLoad();
    if (btlAbortStatus < 0) {
        return;
    }
    BtlCamInit();
    if (btlStartMode == 0) {
        EnvStageLoad();
        if (btlAbortStatus < 0) {
            return;
        }
    }
    EnvLightReset();
    EnvFlareInit();
    EnvShadowInit();
    BtlUnitsInit();
    if (btlAbortStatus < 0) {
        return;
    }
    FxTraceColoursInit();
    EffectInit();
    BtlTargetMenuInit();
    FxHitInit();
    BtlSparksInit();
    PtclBtlDustInit();
    BtlMenuInit();
    if (btlAbortStatus < 0) {
        return;
    }
    IpInit();
    BtlScreenFxInit();
    BtlFadeInit();
    UnitPartsInit();
    TutorialLoad();
    if (btlAbortStatus < 0) {
        return;
    }
    BtlSpoilsRoll();
    FxUnitInit();
    BtlResultInit();
    btlSlowSkip = 0;
    btlSlowTimer = 0;
    btlSlowCounter = 0;
    btlPauseState = 0;
    btlAbortStatus = 0;
    btlPhase = 1;
    btlPhaseStep = 0;
    btlFrameCount = 0;
    btlElapsedVblanks = 1;
    btlStepsToRun = 0.0f;
    btlVictoryVariant = 0;
    if (btlRageDisabled == 0) {
        btlChar3Gauge.unk0 = btlChar3GaugeStart;
    } else {
        btlChar3Gauge.unk0 = 0.0f;
    }
    btlChar3Gauge.unk4 = 0;
    btlChar3Gauge.unk8 = 0;
    if (gSpecialBattle >= 101) {
        btlSaveStatus[0x23] &= 0xF;
    }
    btlFogPending = 3;
}

void BtlExit(void) {
    if (!(btlSkipResultsFlag & 1)) {
        BtlResultsStore();
    }
    BtlModelsRelease();
    BtlMenuExit();
    EnvStageRelease();
    BtlScreenFxRelease();
    EnvFlareRelease();
    EnvShadowRelease();
    BtlTargetMenuRelease();
    FxHitRelease();
    PtclBtlDustRelease();
    UnitEffectAssetsRelease();
    BtlDropModelsRelease();
    TutorialRelease();
    SoundShutdownPrepare();
}

/* Spins until a display frame has gone by. Nothing reads the count. */
static inline void WaitVsync(void) {
    s32 spins = 0;

    while (btlElapsedVblanks <= 0) {
        spins++;
    }
}

/* One frame of the battle: runs the logic once for each display frame that has
 * passed, then draws, then handles leaving and pausing. Returns -1 once the
 * battle is over. */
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
                EnvStageUpdate();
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
        BtlFileReadBeginStub();
    }
    if (btlAbortStatus < 0) {
        return -1;
    }
    if (btlAbortStatus != 0 || ((btlSaveStatus[0x53D] & 0x80) && (btlPads[1].held & 0x30000) == 0x30000 && (btlPads[1].pressed & 8))) {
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
    if ((btlPads[1].pressed & 8) && (btlSaveStatus[0x53D] & 0x80)) {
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
            WaitVsync();
        }
    } else {
        WaitVsync();
    }
    if (btlFlags & 0x20000) {
        return ((s32 (*)(void)) *(s32 *)func_0025E1F0_2Slot)();
    }
    return 0;
}
