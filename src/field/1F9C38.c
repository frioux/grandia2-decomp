#include "common.h"

extern void MsgTick();
extern void func_0019D180();
extern void func_001CBEF0(s8 *);
extern void func_001CC400(s8 *);
extern void *func_001CEE38(s32);
extern void func_001D4E18();
extern void func_001D4F90();
extern void EvtAreaUpdate();
extern void EvtAreaClearAllMoves();
extern void OccUpdate();
extern void OccsUpdate();
extern void FieldMonsterContact();
extern void FieldTalk();
extern void func_001F6340();
extern void func_001F6620();
extern void FldMoveCmdGlobalUpdate();
extern s32 func_002074E8();
extern s32 func_00207778();
extern void func_0020DEB8();
extern void func_0020DF10();
extern void func_00213BF8();
extern void func_00222998();
extern void func_002288A8();
extern void func_0022C0E8();
extern void func_0022FB20();
extern s32 D_00239424;
extern u8 D_002397E8;
extern u8 gFieldShopOpen;
extern s8 D_00239840;
extern u8 D_00239ECC;

void FieldPlayFrame(void) {
    void *temp_v0;
    if (func_00207778() == 0) {
        D_00239ECC += 1;
        func_0022C0E8();
        func_0022FB20();
        func_001CBEF0(&D_00239840);
        func_001D4F90();
        func_0020DF10();
        OccsUpdate();
        OccUpdate();
        func_00222998();
        func_001CC400(&D_00239840);
        EvtAreaUpdate();
        FieldTalk();
        func_001F6620();
        func_001F6340();
        func_001D4E18();
        FldMoveCmdGlobalUpdate();
        func_002288A8();
        if (D_00239424 != 0) {
            func_0019D180();
        }
        func_00213BF8();
        FieldMonsterContact();
        if ((gFieldShopOpen == 0) && (D_002397E8 != 2)) {
            MsgTick(2);
        }
        if (func_002074E8() != 0) {
            if (D_00239840 == 0) {
                D_00239840 = 1;
                temp_v0 = func_001CEE38(0);
                *((s32 *) (((u8 *) temp_v0) + 0x14)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x18)) = 0;
                *((s32 *) (((u8 *) temp_v0) + 0x1C)) = 0;
            }
        } else
            if (D_00239840 == 1) {
            D_00239840 = 0;
        }
        EvtAreaClearAllMoves();
        func_0020DEB8();
        D_00239424 += 1;
    }
}

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 down;
    u32 pressed;
} Pad;
extern Pad *D_00239834;
extern s8 D_002397FF;

void func_001F9DC0(void) {
    if ((D_00239834->held & 0x200) && (D_00239834->pressed & 0x400)) {
        if (D_002397FF == 1) {
            D_002397FF = 0;
        } else {
            D_002397FF = 1;
        }
    }
    if (D_002397FF == 0) {
        if (D_00239834->down & 0x200) {
            FieldPlayFrame();
            return;
        }
    } else if (D_00239834->pressed & 4) {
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
extern s32 func_00192308(s32, s32);
extern void func_0019CA20(void);
extern void func_0019E5E8(void);
extern s32 func_001A2D20(u8);
extern s32 func_001B73A8(void);
extern void func_001CBD20(void);
extern void func_001D5348(void);
extern void MapPathClearSlots(void);
extern s32 func_001F3FD8(void);
extern void FldMoveCmdPoolClear(void);
extern void FldMoveCmdGlobalAdd21(s32);
extern void FldMoveCmdGlobalAdd24(void);
extern s32 func_001FCDE8(void);
extern void FieldSetState(s32);
extern s32 func_002075C0(s32, s32, s32);
extern void func_00207618(s32, s32, s32);
extern s32 func_0020CBE0(void);
extern Actor *func_0020D248(s32);
extern void func_00212908(void);
extern void func_002189B8(void);
extern s32 func_0021F540(void);
extern s32 func_0021FC10(void);
extern void func_00222438(void);
extern s32 func_00225B28(void);
extern u8 *D_00236E48;
extern u32 D_00239428;
extern s32 D_0023942C;
extern s32 D_00239430;
extern s32 D_00239810;
extern s32 D_0023A3A4;

/* state 1: the change to another map, a step a frame */
s32 FieldStateMapChange(void) {
    Actor *leader;

    switch (D_00239428) {
    case 0:
        func_00192308(0x8C5, 0);
        func_00207618(0x1A, 7, 4);
        func_0019E5E8();
        D_00239810 = 0;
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
            func_0021F540();
            func_0020CBE0();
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
        if (func_002074E8() == 1) {
            MsgTick();
            break;
        }
        MsgRunBuiltin();
        D_00239428++;
    case 4:
        if (func_002074E8() == 1) {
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
        if (func_0021FC10() == 0) {
            break;
        }
        D_00239428++;
    case 7:
        if (func_001A2D20(*D_00236E48) == 0) {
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
        func_001CBD20();
        func_001D5348();
        FieldPlaceAtEntry();
        func_0019CA20();
        func_002189B8();
        func_00212908();
        func_00222438();
        MapPathClearSlots();
        D_00239428 = 0;
        MsgTick();
        MsgRequest(0xE000, 0);
        if (func_0020D248(1) != 0) {
            switch (func_001FCDE8()) {
            case 0:
                leader = func_0020D248(9);
                leader->flags |= 1;
                if (func_002075C0(0x19, 1, 0) != 0) {
                    FldMoveCmdGlobalAdd21(0x1E);
                }
                break;
            case 1:
                leader = func_0020D248(9);
                leader->flags |= 1;
                break;
            default:
                leader = func_0020D248(9);
                leader->flags &= ~1;
                break;
            }
        } else {
            leader = func_0020D248(9);
                leader->flags &= ~1;
        }
        D_00239424 = 0;
        FieldSetState(2);
        func_00207618(0x1A, 7, 0);
        D_0023A3A4 = 0;
        FldMoveCmdGlobalAdd24();
        break;
    }
    return 0;
}

extern s32 func_001C58C0(void);
extern u32 D_00239434;
extern s32 D_00239438;
extern s32 D_0023943C;

/* state 5: the change to a map numbered 0x1000 to 0x1FFF */
s32 FieldStateMapChange1000(void) {
    switch (D_00239434) {
    case 0:
        func_00192308(0x8C5, 0);
        func_00207618(0x1A, 7, 4);
        func_0019E5E8();
        FieldMapUnload();
        D_00239810 = 0;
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
            func_0021F540();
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
        if (func_002074E8() == 1) {
            MsgTick();
            break;
        }
        if (func_001A2D20(*D_00236E48) == 0) {
            break;
        }
        D_00239434++;
    case 4:
        MsgRequest(0x1001, 0);
        D_00239434++;
        break;
    case 5:
        if (func_001C58C0() != 0) {
            D_00239434 = 0;
            D_00239424 = 0;
            FieldSetState(6);
            func_00207618(0x1A, 7, 0);
        }
        break;
    }
    return 0;
}
