#include "common.h"
#include "slots.h"

s32 FieldSoftResetRequested(void) {
    return 0;
}

typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} Pad;

extern Pad *gFieldPad2;
extern s8 gDebugEnabled;
extern void EvtSystemFlagSet(s32, s32, s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);

void FieldDebugToggle(void) {
    if ((gFieldPad2->held & 0x202) == 0x202 && (gFieldPad2->pressed & 8)) {
        if (gDebugEnabled == 1) {
            gDebugEnabled = 0;
            EvtSystemFlagSet(0x19, 7, 0);
        } else if (ScriptFlagTestBit(0x19, 6, 1) != 0) {
            gDebugEnabled = ~gDebugEnabled & 1;
            EvtSystemFlagSet(0x19, 7, gDebugEnabled);
        }
    }
}

extern void SndUpdateSlots(void);
extern void MenuApplyScreenOffset(void);
extern void FieldDebugMenu(void);
extern void FldMoveCmdGlobalUpdate(void);
extern void FieldSoftReset(void);
extern void FieldStateBoot(void);
extern s32 FieldStateMapChange(void);
extern s32 FieldStateMapChange1000(void);
extern void FieldStateMap1000(void);
extern s32 FieldStatePlay(void);
extern void FieldDrawLoadingSign(void);
extern void FieldFreeLoadingSign(void);
extern void FieldStateBattle(void);
extern s32 FieldGetState(void);
extern s32 FieldErrorGet(void);
extern void FieldReadUpdate(void);
extern void ScreenFadeDrawAll(void);
extern void FogRestore(void);
extern s32 gFieldLoadingSignFreed;

/* One frame of the field: docs/binaries.md. */
s32 FieldFrameTick(void) {
    s32 state;
    Pad *pad;

    (*(s32 (**)(void)) sdUpdateSlot)();
    FogRestore();
    MenuApplyScreenOffset();
    state = FieldGetState();
    gFieldPad2 = pad = (*(Pad *(**)(s32)) pdGetPeripheralSlot)(6);
    FieldDebugToggle();
    if (FieldSoftResetRequested() == 1) {
        FieldSoftReset();
    }
    if (FieldErrorGet() != 0) {
        (*(void (**)(s32, char *)) njPrintCSlot)(0xF000A, STR_002445F8);
        return 0;
    }
    if (gDebugEnabled == 1) {
        FieldDebugMenu();
    }
    switch (state) {
    case 0:
        FieldStateBoot();
        FieldDrawLoadingSign();
        break;
    case 1:
        FieldStateMapChange();
        if (gFieldLoadingSignFreed == 0) {
            FieldDrawLoadingSign();
        }
        break;
    case 2:
        if (gFieldLoadingSignFreed == 0) {
            FieldFreeLoadingSign();
        }
        gFieldLoadingSignFreed = 1;
        FieldStatePlay();
        break;
    case 3:
        FieldStateBattle();
        FldMoveCmdGlobalUpdate();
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
    ScreenFadeDrawAll();
    FieldReadUpdate();
    return 0;
}
