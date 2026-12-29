#pragma oldas
#include "common.h"
#include "field_draw.h"
#include "field_menu.h"

extern const MenuWindow D_00240178; /* place of the title */
extern NJS_TEXANIM D_00237A88;      /* the title: its texture is the page */

void MenuDrawHelpWindow(void);
s32 MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
s32 MenuTutorialDraw(void);

void MenuTopDrawWindows(void) {
    MenuWindow window = D_00240178;

    MenuDrawHelpWindow();
}

/* Draws the wheel and the title of the page chosen on it. */
void MenuTopDrawPage(void) {
    MenuWindow window = D_00240178;
    s32 page = gMenuWheelPages[D_00237938.choice];

    MenuTutorialDraw();
    if (page < 0) {
        page = 0;
    }
    if (page >= 8) {
        page = 0;
    }
    D_00237A88.texid = page;
    MenuDrawTextCell(&D_00237A88, 0, window.x, window.y);
}
