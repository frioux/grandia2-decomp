/* The battle program's main loop, set up and loading, and exit. */
#include "common.h"
#include "slots.h"


/* what the program that started the battle passes and gets back */
typedef struct {
    u8 unk0[0x1E0];
    s32 result;             /* +0x1E0 */
    u8 unk1E4[0x3C];
    void *buffer;           /* +0x220: its work buffer */
} BtlHandoff;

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

extern s32 btlStartMode;
extern BtlHandoff *btlHandoff;
extern s32 btlAbortStatus;
extern char D_00166200[];
extern s32 D_16C300;
extern s32 D_16C304;
extern s32 D_0016C308;
extern s32 D_0016C30C;
extern void func_0015FE40(void);
extern s32 BtlMainLoop(void);
extern void BtlFreeMemory(void);
extern void *btlTextureMemory;
extern void *btlEggSpells;
extern void *btlChrSkills;
extern void *btlWorkBuffer;
extern volatile s32 btlVblankCount;
extern s32 btlFogPending;
extern void *btlMatrixStack;
extern void *btl3dWork;
extern void *D_0016C318;
extern char D_00166210[];
extern void BtlGraphicsInit(void);
extern void ExportTableInit(void);
extern void func_00144880(void);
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
extern u8 btlOptions[];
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
extern void func_001158B8();
extern void FxHitRelease();
extern void func_00124B20();
extern void func_00125080();
extern void EnvStageRelease();
extern void func_0012C238();
extern void BtlDropModelsRelease();
extern void BtlTargetMenuRelease();
extern void BtlMenuExit();
extern void BtlModelsRelease();
extern void TutorialRelease();
extern void UnitEffectAssetsRelease();
extern u8 D_0016548F;

void BtlSystemInit(void);
void BtlVblankHandler(void);
void BtlFogApply(void);
void BtlLoad(void);

s32 BtlMain(s32 mode, BtlHandoff *arg) {
    s32 width;
    s32 height;
    func_0015FE40();
    scePrintf(D_00166200);
    btlStartMode = mode;
    btlHandoff = arg;
    if (mode == 1) {
        arg->result = 0;
        ((void (*)(s32 *, s32 *)) *(s32 *)syMallocStatSlot)(&D_16C300, &D_16C304);
        D_0016C308 = njCalcTexture(0);
        D_0016C30C = njCalcTexture(1);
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
    D_0016C318 = (s32 *)memAlloc(0x1800);
    ((void (*)(void *))*(s32 *)func_002595A0Slot)(D_0016C318);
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
    func_00144880();
    if (btlAbortStatus < 0) {
        btlAbortStatus = -2;
        return;
    }
    gdFsChangeDir(D_00166210);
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
        if (btlOptions[0x53F] & 1) {
            switch (btlOptions[0x544]) {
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
        btlOptions[0x23] &= 0xF;
    }
    btlFogPending = 3;
}

void BtlExit(void) {
    if (!(D_0016548F & 1)) {
        BtlResultsStore();
    }
    BtlModelsRelease();
    BtlMenuExit();
    EnvStageRelease();
    func_001158B8();
    func_00124B20();
    func_00125080();
    BtlTargetMenuRelease();
    FxHitRelease();
    func_0012C238();
    UnitEffectAssetsRelease();
    BtlDropModelsRelease();
    TutorialRelease();
    SoundShutdownPrepare();
}
