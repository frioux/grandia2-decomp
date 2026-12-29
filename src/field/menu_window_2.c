/* Sliding the menu's windows in and out. A side is 0 up, 1 down, 2 right, 3 left. */
#include "common.h"
#include "field_draw.h"

extern MovingWindow *gMovingWindows;

/* runs a slide to its end */
static inline void MenuWindowFinishSlide(MovingWindow *moving) {
    while (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
}

/* starts a window sliding towards a side over eight frames */
void MenuWindowSlide(s32 index, s32 side, s32 style) {
    MovingWindow *moving = gMovingWindows;
    moving += index;

    MenuWindowFinishSlide(moving);
    moving->window.state = style;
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

/* puts a window 120 to a side, for a slide to bring back */
void MenuWindowPlaceOffside(s32 index, s32 side, s32 style) {
    MovingWindow *moving = gMovingWindows;
    moving += index;

    for (; moving->frames != 0; moving->frames--) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
    }
    moving->window.state = style;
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
