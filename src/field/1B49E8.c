#include "common.h"
#include "field_draw.h"

extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow D_00240A98;

void MenuOptionsDrawWindows(void) {
    MenuWindow window = D_00240A98;

    MenuDrawWindow(&window, 0);
}
