#include "common.h"

extern void TextFontLoad();
extern void BtlUnitInfoInit();
extern void BtlCaptionInit();
extern void MessageInit();
extern void MenuTacticsInit();
extern void func_00116768();
extern void MessageExit();

void BtlMenuInit(void) {
    BtlCaptionInit();
    BtlUnitInfoInit();
    MessageInit();
    MenuTacticsInit();
    TextFontLoad();
}

void BtlMenuExit(void) {
    MessageExit();
    func_00116768();
}
