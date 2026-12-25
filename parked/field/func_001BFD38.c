/* Score 130: the window pointer is in a3 here, a2 on the disc. */
#include "common.h"
#include "field_draw.h"

extern u8 D_002397EA;
extern void func_001BF8F8(MenuWindow *window);

void func_001BFD38(MovingWindow *moving) {
    MenuWindow window;

    if (D_002397EA != 0 && moving->frames != 0) {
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
    func_001BF8F8(&window);
}
