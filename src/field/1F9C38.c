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
extern void func_001F6340();
extern void func_001F6620();
extern void FldMoveCmdGlobalUpdate();
extern s32 MsgBlocksPlay();
extern s32 FieldErrorGet();
extern void FldObjClearAllMoves();
extern void FldObjUpdateMotions();
extern void CamUpdate();
extern void func_00222998();
extern void ParticleDrawAll();
extern void func_0022C0E8();
extern void func_0022FB20();
extern s32 D_00239424;
extern u8 D_002397E8;
extern u8 gFieldShopOpen;
extern s8 gParty;
extern u8 D_00239ECC;

void FieldPlayFrame(void) {
    void *temp_v0;
    if (FieldErrorGet() == 0) {
        D_00239ECC += 1;
        func_0022C0E8();
        func_0022FB20();
        PartyCalcPass(&gParty);
        ChrTenantUpdateMotions();
        FldObjUpdateMotions();
        OccsUpdate();
        OccUpdate();
        func_00222998();
        PartyUpdate(&gParty);
        EvtAreaUpdate();
        FieldTalk();
        func_001F6620();
        func_001F6340();
        ChrTenantUpdate();
        FldMoveCmdGlobalUpdate();
        ParticleDrawAll();
        if (D_00239424 != 0) {
            SndUpdateEmitters();
        }
        CamUpdate();
        FieldMonsterContact();
        if ((gFieldShopOpen == 0) && (D_002397E8 != 2)) {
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
        D_00239424 += 1;
    }
}

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern Pad *gFieldPad;
extern s8 D_002397FF;

void FieldDebugStepFrame(void) {
    if ((gFieldPad->held & 0x200) && (gFieldPad->pressed & 0x400)) {
        if (D_002397FF == 1) {
            D_002397FF = 0;
        } else {
            D_002397FF = 1;
        }
    }
    if (D_002397FF == 0) {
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
extern void func_0019CA20(void);
extern void SndFadeOutSlots(void);
extern s32 MenuLoadResources(u8);
extern s32 func_001B73A8(void);
extern void PartyModelsSetup(void);
extern void func_001D5348(void);
extern void MapPathClearSlots(void);
extern s32 func_001F3FD8(void);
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
extern s32 func_00225B28(void);
extern u8 *D_00236E48;
extern u32 D_00239428;
extern s32 D_0023942C;
extern s32 D_00239430;
extern s32 gFieldVSyncCount;
extern s32 D_0023A3A4;

/* state 1: the change to another map, a step a frame */
s32 FieldStateMapChange(void) {
    Actor *leader;

    switch (D_00239428) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        gFieldVSyncCount = 0;
        D_00239430 = 0;
        D_00239428++;
        break;
    case 1:
        if (D_00239430 < 10) {
            D_00239430++;
            break;
        }
        if (D_0023942C == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            FieldPartyModelsRelease();
            D_0023942C++;
        }
        if (FieldMapLoadTick() != 0) {
            D_0023942C = 0;
            D_00239430 = 0;
            D_00239428++;
        }
        break;
    case 2:
        func_001B73A8();
        MsgRequest(0x1000, 0);
        D_00239428++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        MsgRunBuiltin();
        D_00239428++;
    case 4:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        D_00239428++;
    case 5:
        if (func_00225B28() == 0) {
            break;
        }
        D_00239428++;
    case 6:
        if (FldBgReadFile() == 0) {
            break;
        }
        D_00239428++;
    case 7:
        if (MenuLoadResources(*D_00236E48) == 0) {
            break;
        }
        D_00239428++;
    case 8:
        MsgRequest(0x1001, 0);
        func_001F3FD8();
        D_00239428++;
        break;
    case 9:
        FldMoveCmdPoolClear();
        PartyModelsSetup();
        func_001D5348();
        FieldPlaceAtEntry();
        func_0019CA20();
        FldPointLightApplyTime();
        CamRoomInit();
        FogApplyPreset();
        MapPathClearSlots();
        D_00239428 = 0;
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
        D_00239424 = 0;
        FieldSetState(2);
        ScriptFlagsSet(0x1A, 7, 0);
        D_0023A3A4 = 0;
        FldMoveCmdGlobalAdd24();
        break;
    }
    return 0;
}

extern s32 AreaMapOpen(void);
extern u32 D_00239434;
extern s32 D_00239438;
extern s32 D_0023943C;

/* state 5: the change to a map numbered 0x1000 to 0x1FFF */
s32 FieldStateMapChange1000(void) {
    switch (D_00239434) {
    case 0:
        EvtScnrFlagSet(0x8C5, 0);
        ScriptFlagsSet(0x1A, 7, 4);
        SndFadeOutSlots();
        FieldMapUnload();
        gFieldVSyncCount = 0;
        D_0023943C = 0;
        D_00239434++;
        break;
    case 1:
        if (D_0023943C < 10) {
            D_0023943C++;
            break;
        }
        if (D_00239438 == 0) {
            SndReleaseAll();
            FieldMapUnload();
            FldBgReset();
            D_00239438++;
        }
        if (FieldMapLoadTick() != 0) {
            D_00239438 = 0;
            D_0023943C = 0;
            D_00239434++;
        }
        break;
    case 2:
        MsgRequest(0x1000, 0);
        D_00239434++;
        break;
    case 3:
        if (MsgBlocksPlay() == 1) {
            MsgTick();
            break;
        }
        if (MenuLoadResources(*D_00236E48) == 0) {
            break;
        }
        D_00239434++;
    case 4:
        MsgRequest(0x1001, 0);
        D_00239434++;
        break;
    case 5:
        if (AreaMapOpen() != 0) {
            D_00239434 = 0;
            D_00239424 = 0;
            FieldSetState(6);
            ScriptFlagsSet(0x1A, 7, 0);
        }
        break;
    }
    return 0;
}
