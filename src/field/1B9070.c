#include "common.h"
#include "field_draw.h"

extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow D_00240D70;

void MenuDrawHelpWindow(void) {
    MenuWindow window = D_00240D70;

    MenuDrawWindow(&window, 0);
}
