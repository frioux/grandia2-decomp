#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow window[5];
} Places;

extern Places gMenuItemWindowPlaces;
extern u16 gMenuPage;

void MenuDrawWindow(MenuWindow *window, s32 arg);
void MenuDrawWindowDivider(MenuWindow *window, s32 arg);
void MenuDrawHelpWindow(void);

/* draws the windows of the item screen that is open */
void MenuItemDrawWindows(void) {
    Places places = gMenuItemWindowPlaces;

    switch (gMenuPage) {
    case 0:
        MenuDrawWindow(&places.window[0], 0);
        MenuDrawWindowDivider(&places.window[4], 0);
        break;
    case 0x100:
    case 0x110:
    case 0x120:
        MenuDrawWindow(&places.window[2], 0);
        MenuDrawHelpWindow();
        if (gMenuPage != 0x110) {
            MenuDrawWindow(&places.window[1], 0);
        }
        break;
    case 0x130:
        MenuDrawWindow(&places.window[2], 0);
        MenuDrawWindow(&places.window[1], 0);
        MenuDrawHelpWindow();
        break;
    }
}
