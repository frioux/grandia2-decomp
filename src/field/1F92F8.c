#include "common.h"
#include "slots.h"

extern s32 FieldMapRequest(s32, s32);
extern void ScriptVarsBind(void);
extern void SndInit(void);
extern s32 TextInit(void);
extern void FieldCompassSpritesInit(void);
extern void MsgTileGridInit(void);
extern s32 MenuLoadResourcesStep(void);
extern s32 FieldStartupPartySetup(void);
extern void FieldAfsPartitionsLoad(void);
extern void FieldMapListRead(void);
extern void McInit(void);
extern s32 FieldIniStartMapGet(void);
extern s32 FieldIniStartPointGet(void);
extern void FieldIniApply(void);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyLoad(void);
extern void FieldPartyArrange(void);
extern s32 FldTreasureLoadStep(void);
extern void CamFieldInit(void);
extern void FldPointLightInit(void);
extern void FieldModelDrawFuncsInit(void);
extern void FogInit(void);
extern void TexDefaultSetMark(s32);
extern u16 *gSaveMapNumber;
extern u32 gFieldBootStep;
extern s32 gFieldProgramArg;
extern s32 gFieldStartDate[];

/* state 0 of the field: starting up, a step a frame, then the first map */
void FieldStateBoot(void) {
    switch (gFieldBootStep) {
    case 0:
        SndInit();
        FieldAfsPartitionsLoad();
        gFieldBootStep++;
        break;
    case 1:
        if (MenuLoadResourcesStep() != 1) {
            break;
        }
        gFieldBootStep++;
    case 2:
        TextInit();
        gFieldBootStep++;
        break;
    case 3:
        FieldIniApply();
        ScriptVarsBind();
        FieldStartupPartySetup();
        gFieldBootStep++;
        break;
    case 4:
        if (FieldPartyLoad() != 1) {
            break;
        }
        gFieldBootStep++;
    case 5:
        if (FldTreasureLoadStep() != 1) {
            break;
        }
        gFieldBootStep++;
    case 6:
        TexDefaultSetMark(0x7000);
        CamFieldInit();
        FldPointLightInit();
        McInit();
        FieldModelDrawFuncsInit();
        FogInit();
        FieldPartyArrange();
        MsgTileGridInit();
        FieldCompassSpritesInit();
        FieldMapListRead();
        ScriptFlagsSet(0x1A, 7, 3);
        gFieldBootStep++;
        break;
    case 7:
        (*(s32 (**)(s32 *)) syRtcGetDateSlot)(gFieldStartDate);
        if (gFieldProgramArg & 0x10) {
            FieldMapRequest(0xD000, 1);
        } else if (gFieldProgramArg & 1) {
            FieldMapRequest(*gSaveMapNumber, -1);
        } else {
            s32 map = FieldIniStartMapGet();

            FieldMapRequest(map, FieldIniStartPointGet());
        }
        gFieldBootStep++;
        break;
    }
}

extern void SndStopAll(void);
extern void FieldFatalError(s32);
extern void FieldBattleParamsFree(void);
extern void McSyncWait(void);
extern void FieldHeapFreeAll(void);
extern s32 gFieldHeapFreeAtStart;
extern s32 gFieldHeapBlockAtStart;

/* leaving the field: releases what it holds and checks that two counts came
   back to what they were at the start */
void FieldShutdown(void) {
    s32 info[2];

    McSyncWait();
    FieldBattleParamsFree();
    SndStopAll();
    syMallocStat(&info[0], &info[1]);
    FieldHeapFreeAll();
    syMallocStat(&info[0], &info[1]);
    if (info[0] != gFieldHeapFreeAtStart) {
        FieldFatalError(1);
    }
    if (info[1] != gFieldHeapBlockAtStart) {
        FieldFatalError(2);
    }
    vmsLcdUpdateBoot();
    njWaitVSync();
    njSetVSyncFunction(0);
    njStopDisplay();
    func_00258FB8();
    njReleaseTextureAll();
}
