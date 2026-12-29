#include "common.h"
#include "slots.h"

s32 func_001FA328(void) {
    return 0;
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} Pad;

extern Pad *gFieldPad2;
extern s8 D_002397FD;
extern void EvtSystemFlagSet(s32, s32, s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);

void func_001FA330(void) {
    if ((gFieldPad2->held & 0x202) == 0x202 && (gFieldPad2->pressed & 8)) {
        if (D_002397FD == 1) {
            D_002397FD = 0;
            EvtSystemFlagSet(0x19, 7, 0);
        } else if (ScriptFlagTestBit(0x19, 6, 1) != 0) {
            D_002397FD = ~D_002397FD & 1;
            EvtSystemFlagSet(0x19, 7, D_002397FD);
        }
    }
}

extern void SndUpdateSlots(void);
extern void func_001A8CB0(void);
extern void FieldDebugMenu(void);
extern void func_001F7510(void);
extern void func_001F8288(void);
extern void FieldStateBoot(void);
extern s32 FieldStateMapChange(void);
extern s32 FieldStateMapChange1000(void);
extern void FieldStateMap1000(void);
extern s32 FieldStatePlay(void);
extern void func_001FAAF8(void);
extern void func_001FABC0(void);
extern void FieldStateBattle(void);
extern s32 FieldGetState(void);
extern s32 func_00207778(void);
extern void FieldReadUpdate(void);
extern void func_00221FF0(void);
extern void func_00222188(void);
extern s32 D_00239440;

/* One frame of the field: docs/binaries.md. */
s32 FieldFrameTick(void) {
    s32 state;
    Pad *pad;

    (*(s32 (**)(void)) sdUpdateSlot)();
    func_00222188();
    func_001A8CB0();
    state = FieldGetState();
    gFieldPad2 = pad = (*(Pad *(**)(s32)) func_0025EAD0Slot)(6);
    func_001FA330();
    if (func_001FA328() == 1) {
        func_001F8288();
    }
    if (func_00207778() != 0) {
        (*(void (**)(s32, char *)) njPrintCSlot)(0xF000A, STR_002445F8);
        return 0;
    }
    if (D_002397FD == 1) {
        FieldDebugMenu();
    }
    switch (state) {
    case 0:
        FieldStateBoot();
        func_001FAAF8();
        break;
    case 1:
        FieldStateMapChange();
        if (D_00239440 == 0) {
            func_001FAAF8();
        }
        break;
    case 2:
        if (D_00239440 == 0) {
            func_001FABC0();
        }
        D_00239440 = 1;
        FieldStatePlay();
        break;
    case 3:
        FieldStateBattle();
        func_001F7510();
        break;
    case 4:
        break;
    case 5:
        FieldStateMapChange1000();
        break;
    case 6:
        FieldStateMap1000();
        break;
    }
    SndUpdateSlots();
    func_00221FF0();
    FieldReadUpdate();
    return 0;
}
