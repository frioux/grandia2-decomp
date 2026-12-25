#include "common.h"
#include "field_draw.h"

extern void func_001BF0A0(MenuWindow *window, s32 style);

/* one frame of a sliding window: move it, fade it by its style, draw it */
void func_001BF728(MovingWindow *moving, s32 style) {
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
            //{
            window.alpha = (8 - moving->frames) * 0.075 + 0.4;
//|
            do {
                window.alpha = (8 - moving->frames) * 0.075 + 0.4;
            } while (0);
//}
        } else {
            window.alpha = 1.0f;
        }
        moving->window.alpha = window.alpha;
    } else if (moving->window.unk0 == 2) {
        if (moving->frames != 0) {
            //{
            window.alpha = moving->frames * 0.075 + 0.4;
//|
            do {
                window.alpha = moving->frames * 0.075 + 0.4;
            } while (0);
//|
            f32 t = moving->frames * 0.075 + 0.4;
            window.alpha = t;
//}
        } else {
            window.alpha = 0.0f;
        }
        moving->window.alpha = window.alpha;
    } else if (moving->window.unk0 == 3) {
        window.alpha = moving->window.alpha;
    }
    window.pri = moving->window.pri;
    if (window.alpha != 0.0f && !(x >= 640.0f) && !(y >= 480.0f)) {
        func_001BF0A0(&window, style);
        window.alpha = 1.0f;
    }
}
