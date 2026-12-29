#include "common.h"
#include "field_draw.h"

extern u8 gFieldShopOpen;
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);

void MenuMovingWindowDrawDivider(MovingWindow *moving, s32 style) {
    MenuWindow window;

    if (gFieldShopOpen != 0 && moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
    window.unk0 = moving->window.unk0;
    window.width = moving->window.width;
    window.height = moving->window.height;
    window.x = moving->window.x;
    window.y = moving->window.y;
    window.alpha = moving->window.alpha;
    window.pri = moving->window.pri;
    MenuDrawWindowDivider(&window, style);
}
