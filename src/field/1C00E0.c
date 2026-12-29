#include "common.h"
#include "field_draw.h"

extern MovingWindow *gMovingWindows;

void MenuWindowPlaceOffside(s32 index, s32 side, s32 style) {
    MovingWindow *moving = gMovingWindows;
    moving += index;

    for (; moving->frames != 0; moving->frames--) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
    }
    moving->window.unk0 = style;
    switch (side) {
    case 0:
        moving->window.y -= 120.0f;
        break;
    case 1:
        moving->window.y += 120.0f;
        break;
    case 2:
        moving->window.x += 120.0f;
        break;
    case 3:
        moving->window.x -= 120.0f;
        break;
    }
}
