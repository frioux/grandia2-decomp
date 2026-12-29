#include "common.h"

extern void BtlUnitInfoUpdate();
extern void BtlCaptionUpdate();
extern void MessageUpdate();
extern void MenuTacticsAnimUpdate();
extern void BtlUnitInfoDraw();
extern void BtlCaptionDraw();
extern void MessageDraw();
extern void MenuTacticsDraw();

void BtlMenuUpdate(void) {
    BtlUnitInfoUpdate();
    BtlCaptionUpdate();
    MessageUpdate();
    MenuTacticsAnimUpdate();
}

void BtlMenuDraw(void) {
    BtlUnitInfoDraw();
    BtlCaptionDraw();
    MessageDraw();
    MenuTacticsDraw();
}
