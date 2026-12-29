#include "common.h"
#include "slots.h"

extern s32 EvtScnrFlagGet(s32);
extern void MenuFreeTextures(s32);
extern void MenuLoadItemTextures();
extern void MenuLoadPalettes();
extern void MenuSetupStatusLabels();
extern void MenuSetupShopLabels();
extern void EvtMsgTileGridClear();
extern s32 ScriptFlagsGet(s32, s32);
extern s32 gScreenScaleIndex;
extern s32 gFieldMenuDir;

void MenuTextReset(void) {
    gdFsSetDir(gFieldMenuDir);
    gScreenScaleIndex = 3;
    EvtMsgTileGridClear();
    if (!((EvtScnrFlagGet(0x8DF) == 0) || (ScriptFlagsGet(0x1A, 7) == 2)))
        return;
    MenuFreeTextures(1);
    MenuLoadItemTextures();
    MenuLoadPalettes();
    if (EvtScnrFlagGet(0x8DF) != 0) {
        MenuSetupShopLabels();
    } else {
        MenuSetupStatusLabels();
    }
}
