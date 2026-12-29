#include "common.h"

typedef struct  {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Color108AF0;
typedef struct  {
    u8 pad0[0x220];
    void *buffer;
} Arg108AF0;
typedef struct  {
    f32 unk0;
    s32 unk4;
    s32 unk8;
} Unk1656D0;
extern s32 btlFogPending;
extern s32 btlStartMode;
extern Arg108AF0 *btlHandoff;
extern void *btlWorkBuffer;
extern s32 gSpecialBattle;
extern u8 btlOptions[];
extern u8 btlStageSetup[];
extern s32 btlMovieReady;
extern s32 btlAbortStatus;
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
extern volatile s32 btlElapsedVblanks;
extern f32 btlStepsToRun;
extern void BtlScreenTexCreate(void);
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

void BtlLoad(void) {
    Color108AF0 color;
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
        ((void (*)(s32 *, s32 *)) (*((s32 *) 0x1017B8)))(&width, &height);
        spare = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(height + 0xFFDFFFE0);
        btlWorkBuffer = ((s32 *(*)(s32)) (*((s32 *) 0x1017A8)))(0x200000);
        ((void (*)(void *)) (*((s32 *) 0x101798)))(spare);
    } else {
        btlWorkBuffer = btlHandoff->buffer;
        btlHandoff->buffer = (void *) 0;
    }
    ((void (*)(s32)) (*((s32 *) 0x100594)))(0x100);
    ((void (*)(u32, s32)) (*((s32 *) 0x10097C)))(0xFFFFFFFF, 0);
    color.r = (color.g = (color.b = (color.a = 1.0f)));
    ((void (*)(Color108AF0 *)) (*((s32 *) 0x100980)))(&color);
    ((void (*)(s32)) (*((s32 *) 0x100A5C)))(0);
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(0);
    ((void (*)(s32)) (*((s32 *) 0x100A64)))(3);
    ((void (*)(s32)) (*((s32 *) 0x100968)))(0x80);
    ((void (*)(s32)) (*((s32 *) 0x100958)))(0);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100954)))(0, 0, 0);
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
