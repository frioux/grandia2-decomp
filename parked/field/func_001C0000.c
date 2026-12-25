/* Score 100: a pointer is in a3 here, v1 on the disc. */
#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;

static inline void Finish(MovingWindow *moving) {
    while (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
    }
}

void func_001C0000(s32 index, s32 side, s32 style) {
    MovingWindow *moving = &D_0023848C[index];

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
