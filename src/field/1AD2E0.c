#pragma oldas
#include "common.h"
#include "field_draw.h"
#include "field_menu.h"

extern const MenuWindow D_00240178; /* place of the title */
extern NJS_TEXANIM D_00237A88;      /* the title: its texture is the page */

void func_001B9070(void);
s32 func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
s32 func_001C0A18(void);

void func_001AD2E0(void) {
    MenuWindow window = D_00240178;

    func_001B9070();
}

/* Draws the wheel and the title of the page chosen on it. */
void MenuDrawWheel(void) {
    MenuWindow window = D_00240178;
    s32 page = gMenuWheelPages[D_00237938.choice];

    func_001C0A18();
    if (page < 0) {
        page = 0;
    }
    if (page >= 8) {
        page = 0;
    }
    D_00237A88.texid = page;
    func_001BBC70(&D_00237A88, 0, window.x, window.y);
}
