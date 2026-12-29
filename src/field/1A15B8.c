#include "common.h"
#include "slots.h"

extern s32 EvtScnrFlagGet(s32);
extern void func_001A1E50(s32);
extern void func_001A2110();
extern void func_001A23F0();
extern void MenuSetupStatusLabels();
extern void MenuSetupShopLabels();
extern void EvtMsgTileGridClear();
extern s32 ScriptFlagsGet(s32, s32);
extern s32 gScreenScaleIndex;
extern s32 D_0023A354;

void func_001A15B8(void) {
    func_00255838(D_0023A354);
    gScreenScaleIndex = 3;
    EvtMsgTileGridClear();
    if (!((EvtScnrFlagGet(0x8DF) == 0) || (ScriptFlagsGet(0x1A, 7) == 2)))
        return;
    func_001A1E50(1);
    func_001A2110();
    func_001A23F0();
    if (EvtScnrFlagGet(0x8DF) != 0) {
        MenuSetupShopLabels();
    } else {
        MenuSetupStatusLabels();
    }
}
