#include "common.h"

extern void MsgTick();
extern void SndUpdateEmitters();
extern void PartyCalcPass(s8 *);
extern void PartyUpdate(s8 *);
extern void *PartyMemberGet(s32);
extern void ChrTenantUpdate();
extern void ChrTenantUpdateMotions();
extern void EvtAreaUpdate();
extern void EvtAreaClearMoveAll();
extern void OccUpdate();
extern void OccsUpdate();
extern void FieldMonsterContact();
extern void FieldTalk();
extern void FldTreasureSwitchTick();
extern void FldTreasureTakeUpdate();
extern void FldMoveCmdGlobalUpdate();
extern s32 MsgBlocksPlay();
extern s32 FieldErrorGet();
extern void FldObjClearAllMoves();
extern void FldObjUpdateMotions();
extern void CamUpdate();
extern void FldRainUpdate();
extern void ParticleDrawAll();
extern void MiniGameUpdate();
extern void LaneGameUpdate();
extern s32 gFieldPlayFrames;
extern u8 gFieldAreaMapOpen;
extern u8 gFieldShopOpen;
extern s8 gParty;
extern u8 gFieldPlayFramesThisTick;

void FieldPlayFrame(void) {
    void *temp_v0;
    if (FieldErrorGet() == 0) {
        gFieldPlayFramesThisTick += 1;
        MiniGameUpdate();
        LaneGameUpdate();
        PartyCalcPass(&gParty);
        ChrTenantUpdateMotions();
        FldObjUpdateMotions();
        OccsUpdate();
        OccUpdate();
        FldRainUpdate();
        PartyUpdate(&gParty);
        EvtAreaUpdate();
        FieldTalk();
        FldTreasureTakeUpdate();
        FldTreasureSwitchTick();
        ChrTenantUpdate();
        FldMoveCmdGlobalUpdate();
        ParticleDrawAll();
        if (gFieldPlayFrames != 0) {
            SndUpdateEmitters();
        }
        CamUpdate();
        FieldMonsterContact();
        if ((gFieldShopOpen == 0) && (gFieldAreaMapOpen != 2)) {
            MsgTick(2);
        }
        if (MsgBlocksPlay() != 0) {
            if (gParty == 0) {
                gParty = 1;
                temp_v0 = PartyMemberGet(0);
                *((s32 *) (((u8 *) temp_v0) + 0x14)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x18)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x1C)) = 0;
            }
        } else
            if (gParty == 1) {
            gParty = 0;
        }
        EvtAreaClearMoveAll();
        FldObjClearAllMoves();
        gFieldPlayFrames += 1;
    }
}

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern Pad *gFieldPad;
extern s8 gDebugFrameStepOn;

void FieldDebugStepFrame(void) {
    if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 0x400)) {
        if (gDebugFrameStepOn == 1) {
            gDebugFrameStepOn = 0;
        } else {
            gDebugFrameStepOn = 1;
        }
    }
    if (gDebugFrameStepOn == 0) {
        if (gFieldPad->down & 0x200) {
            FieldPlayFrame();
            return;
        }
    } else if (gFieldPad->pressed & 4) {
        FieldPlayFrame();
    }
}

typedef struct {
    u8 pad0[8];
    u16 flags;
} Actor;
extern s32 FieldMapUnload(void);
extern s32 FieldMapLoadTick(void);
extern void FieldPlaceAtEntry(void);
extern s32 MsgRequest(s32, s32);
extern s32 MsgRunBuiltin(void);
extern void SndReleaseAll(void);
extern s32 EvtScnrFlagSet(s32, s32);
extern void SndApplyMapSettings(void);
extern void SndFadeOutSlots(void);
extern s32 MenuLoadResources(u8);
extern s32 FieldCompassCollectPlaces(void);
extern void PartyModelsSetup(void);
extern void ChrTenantLightsSetup(void);
extern void MapPathClearSlots(void);
extern s32 FldTreasureRestoreOpened(void);
extern void FldMoveCmdPoolClear(void);
extern void FldMoveCmdGlobalAdd21(s32);
extern void FldMoveCmdGlobalAdd24(void);
extern s32 FieldCamGetZoomMode(void);
extern void FieldSetState(s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyModelsRelease(void);
extern Actor *PartyGetMemberById(s32);
extern void CamRoomInit(void);
extern void FldPointLightApplyTime(void);
extern s32 FldBgReset(void);
extern s32 FldBgReadFile(void);
extern void FogApplyPreset(void);
extern s32 FldSkyLoadStep(void);
extern u8 *gSaveMenuSetPtr;
extern u32 gFieldMapChangeStep;
extern s32 gFieldMapChangeUnloaded;
extern s32 gFieldMapChangeWait;
extern s32 gFieldVSyncCount;
extern s32 gFieldProgramArg;

/* state 1: the change to another map, a step a frame */
s32 FieldStateMapChange(void) {
    Actor *leader;

    switch (gFieldMapChangeStep) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        gFieldVSyncCount = 0;
        gFieldMapChangeWait = 0;
        gFieldMapChangeStep++;
        break;
    case 1:
        if (gFieldMapChangeWait < 10) {
            gFieldMapChangeWait++;
            break;
        }
        if (gFieldMapChangeUnloaded == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            FieldPartyModelsRelease();
            gFieldMapChangeUnloaded++;
        }
        if (FieldMapLoadTick() != 0) {
            gFieldMapChangeUnloaded = 0;
            gFieldMapChangeWait = 0;
            gFieldMapChangeStep++;
        }
        break;
    case 2:
        FieldCompassCollectPlaces();
        MsgRequest(0x1000, 0);
        gFieldMapChangeStep++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        MsgRunBuiltin();
        gFieldMapChangeStep++;
    case 4:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        gFieldMapChangeStep++;
    case 5:
        if (FldSkyLoadStep() == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 6:
        if (FldBgReadFile() == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 7:
        if (MenuLoadResources(*gSaveMenuSetPtr) == 0) {
            break;
        }
        gFieldMapChangeStep++;
    case 8:
        MsgRequest(0x1001, 0);
        FldTreasureRestoreOpened();
        gFieldMapChangeStep++;
        break;
    case 9:
        FldMoveCmdPoolClear();
        PartyModelsSetup();
        ChrTenantLightsSetup();
        FieldPlaceAtEntry();
        SndApplyMapSettings();
        FldPointLightApplyTime();
        CamRoomInit();
        FogApplyPreset();
        MapPathClearSlots();
        gFieldMapChangeStep = 0;
        MsgTick();
        MsgRequest(0xE000, 0);
        if (PartyGetMemberById(1) != 0) {
            switch (FieldCamGetZoomMode()) {
            case 0:
                leader = PartyGetMemberById(9);
                leader->flags |= 1;
                if (ScriptFlagTestBit(0x19, 1, 0) != 0) {
                    FldMoveCmdGlobalAdd21(0x1E);
                }
                break;
            case 1:
                leader = PartyGetMemberById(9);
                leader->flags |= 1;
                break;
            default:
                leader = PartyGetMemberById(9);
                leader->flags &= ~1;
                break;
            }
        } else {
            leader = PartyGetMemberById(9);
                leader->flags &= ~1;
        }
        gFieldPlayFrames = 0;
        FieldSetState(2);
        ScriptFlagsSet(0x1A, 7, 0);
        gFieldProgramArg = 0;
        FldMoveCmdGlobalAdd24();
        break;
    }
    return 0;
}

extern s32 AreaMapOpen(void);
extern u32 gFieldMapChange1000Step;
extern s32 gFieldMapChange1000Unloaded;
extern s32 gFieldMapChange1000Wait;

/* state 5: the change to a map numbered 0x1000 to 0x1FFF */
s32 FieldStateMapChange1000(void) {
    switch (gFieldMapChange1000Step) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        FieldMapUnload();
        gFieldVSyncCount = 0;
        gFieldMapChange1000Wait = 0;
        gFieldMapChange1000Step++;
        break;
    case 1:
        if (gFieldMapChange1000Wait < 10) {
            gFieldMapChange1000Wait++;
            break;
        }
        if (gFieldMapChange1000Unloaded == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            gFieldMapChange1000Unloaded++;
        }
        if (FieldMapLoadTick() != 0) {
            gFieldMapChange1000Unloaded = 0;
            gFieldMapChange1000Wait = 0;
            gFieldMapChange1000Step++;
        }
        break;
    case 2:
        MsgRequest(0x1000, 0);
        gFieldMapChange1000Step++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        if (MenuLoadResources(*gSaveMenuSetPtr) == 0) {
            break;
        }
        gFieldMapChange1000Step++;
    case 4:
        MsgRequest(0x1001, 0);
        gFieldMapChange1000Step++;
        break;
    case 5:
        if (AreaMapOpen() != 0) {
            gFieldMapChange1000Step = 0;
            gFieldPlayFrames = 0;
            FieldSetState(6);
            ScriptFlagsSet(0x1A, 7, 0);
        }
        break;
    }
    return 0;
}
