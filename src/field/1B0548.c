#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;
} MenuState;

typedef struct {
    MenuWindow windows[9];
} MenuLayout;
#define sysMemcpy (((void *(**)(void *, void *, s32))memcpySlot)[0])
extern MenuLayout gMenuStatusWindowPlaces;
extern MenuState gMenuState;
extern u16 gMenuPage;
extern MovingWindow *gMovingWindows;
extern void MenuDrawHelpWindow(void);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);

void MenuStatusDrawWindows(void) {
    MenuLayout layout = gMenuStatusWindowPlaces;
    MovingWindow moving;
    s32 hidden = gMenuState.unk4C;
    MovingWindow *panels = gMovingWindows;

    switch (gMenuPage) {
    case 0x3000:
        MenuDrawHelpWindow();
        MenuDrawWindow(&layout.windows[7], 0);
        break;
    case 0x3100:
    case 0x3110:
        sysMemcpy(&moving, &panels[1], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 136.0f;
        MenuMovingWindowDrawDivider(&moving, 0);
        MenuDrawWindow(&layout.windows[1], 0);
        MenuDrawWindowDivider(&layout.windows[4], 0);
        if (hidden == 0) {
            MenuDrawWindowDivider(&layout.windows[5], 0);
            MenuDrawWindowDivider(&layout.windows[6], 0);
        }
        MenuDrawWindow(&layout.windows[2], 0);
        break;
    }
}
