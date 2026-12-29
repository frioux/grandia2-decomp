#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Place;

typedef struct {
    Place place[5];
} Places;

extern Places gMenuItemWindowPlaces;
extern u16 gMenuPage;

void MenuDrawWindow(Place *place, s32 arg);
void MenuDrawWindowDivider(Place *place, s32 arg);
void MenuDrawHelpWindow(void);

void MenuItemDrawWindows(void) {
    Places places = gMenuItemWindowPlaces;

    switch (gMenuPage) {
    case 0:
        MenuDrawWindow(&places.place[0], 0);
        MenuDrawWindowDivider(&places.place[4], 0);
        break;
    case 0x100:
    case 0x110:
    case 0x120:
        MenuDrawWindow(&places.place[2], 0);
        MenuDrawHelpWindow();
        if (gMenuPage != 0x110) {
            MenuDrawWindow(&places.place[1], 0);
        }
        break;
    case 0x130:
        MenuDrawWindow(&places.place[2], 0);
        MenuDrawWindow(&places.place[1], 0);
        MenuDrawHelpWindow();
        break;
    }
}
