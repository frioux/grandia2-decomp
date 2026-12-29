#include "common.h"
#include "field_draw.h"

extern void MenuDrawWindow(MenuWindow *window, s32 style);


/* one frame of a sliding window: move it, fade it by its style, draw it */
void MenuMovingWindowDraw(MovingWindow *moving, s32 style) {
    MenuWindow window;
    f32 x;
    f32 y;

    if (moving->window.unk0 == 0) {
        return;
    }
    if (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
    window.unk0 = moving->window.unk0;
    window.width = moving->window.width;
    window.height = moving->window.height;
    x = moving->window.x;
    y = moving->window.y;
    window.x = x;
    window.y = y;
    if (moving->window.unk0 == 1) {
        if (moving->frames != 0) {
            window.alpha = moving->window.alpha = (8 - moving->frames) * 0.075 + 0.4;
        } else {
            window.alpha = moving->window.alpha = 1.0f;
        }
    } else if (moving->window.unk0 == 2) {
        if (moving->frames != 0) {
            window.alpha = moving->window.alpha = moving->frames * 0.075 + 0.4;
        } else {
            window.alpha = moving->window.alpha = 0.0f;
        }
    } else if (moving->window.unk0 == 3) {
        window.alpha = moving->window.alpha;
    }
    window.pri = moving->window.pri;
    if (window.alpha != 0.0f && !(x >= 640.0f) && !(y >= 480.0f)) {
        MenuDrawWindow(&window, style);
        window.alpha = 1.0f;
    }
}
