#include "common.h"
#include "field_draw.h"

extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow gMenuHelpWindowPlace;

void MenuDrawHelpWindow(void) {
    MenuWindow window = gMenuHelpWindowPlace;

    MenuDrawWindow(&window, 0);
}
