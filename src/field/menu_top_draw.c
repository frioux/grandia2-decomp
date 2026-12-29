/*
 * Drawing the menu's top page.
 */
#pragma oldas

#include "common.h"
#include "field_draw.h"
#include "field_menu.h"

extern const MenuWindow gMenuTopTitlePlace; /* place of the title */
extern NJS_TEXANIM gMenuTopTextAnim;      /* the title: its texture is the page */

void MenuDrawHelpWindow(void);
s32 MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
s32 MenuTutorialDraw(void);

void MenuTopDrawWindows(void) {
    MenuWindow window = gMenuTopTitlePlace;

    MenuDrawHelpWindow();
}

/* Draws the wheel and the title of the page chosen on it. */
void MenuTopDrawPage(void) {
    MenuWindow window = gMenuTopTitlePlace;
    s32 page = gMenuWheelPages[gMenuWheel.choice];

    MenuTutorialDraw();
    if (page < 0) {
        page = 0;
    }
    if (page >= 8) {
        page = 0;
    }
    gMenuTopTextAnim.texid = page;
    MenuDrawTextCell(&gMenuTopTextAnim, 0, window.x, window.y);
}
