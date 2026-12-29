#include "common.h"
#include "slots.h"

extern void McUnmount(void);
extern void MenuScreenFade(s32);
extern s32 gMenuCardStep;
extern u8 gFieldMenuOpen;
extern u16 gMenuPage;
extern void SaveCardOpen(s32);

void SaveCardSwitchOut(void) {
    McUnmount();
}

void func_00204B50(void) {
}

void func_00204B58(void) {
}

void SaveScreenOpen(void) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE000;
    mcInit(0, 0, 0, 0);
    MenuScreenFade(1);
}

void SaveScreenOpenWithCard(s32 arg0) {
    gFieldMenuOpen = 1;
    gMenuCardStep = 1;
    gMenuPage = 0xE800;
    func_00204B50();
    SaveCardOpen(arg0);
}
