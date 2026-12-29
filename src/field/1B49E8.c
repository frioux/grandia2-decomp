#include "common.h"
#include "field_draw.h"

extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow gMenuOptionsWindowPlace;

void MenuOptionsDrawWindows(void) {
    MenuWindow window = gMenuOptionsWindowPlace;

    MenuDrawWindow(&window, 0);
}
