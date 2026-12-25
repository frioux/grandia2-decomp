#include "common.h"
#include "field_draw.h"

extern u8 gFieldShopOpen;
extern void func_001BF8F8(MenuWindow *window, s32 style);

void func_001BFD38(MovingWindow *moving, s32 style) {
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
    func_001BF8F8(&window, style);
}
