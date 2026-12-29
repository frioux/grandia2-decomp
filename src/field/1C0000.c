#include "common.h"
#include "field_draw.h"

extern MovingWindow *gMovingWindows;

static inline void Finish(MovingWindow *moving) {
    while (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
}

void MenuWindowSlide(s32 index, s32 side, s32 style) {
    MovingWindow *moving = gMovingWindows;
    moving += index;

    Finish(moving);
    moving->window.unk0 = style;
    moving->dx = 0.0f;
    moving->dy = 0.0f;
    switch (side) {
    case 0:
        moving->dy = -15.0f;
        break;
    case 1:
        moving->dy = 15.0f;
        break;
    case 2:
        moving->dx = 15.0f;
        break;
    case 3:
        moving->dx = -15.0f;
        break;
    }
    moving->frames = 8;
}
