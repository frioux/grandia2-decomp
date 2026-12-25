/* Score 100: a pointer is in a3 here, v1 on the disc. */
#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;

void func_001C00E0(s32 index, s32 side, s32 style) {
    MovingWindow *moving = &D_0023848C[index];

    while (moving->frames != 0) {
        moving->window.x += moving->dx;
        moving->window.y += moving->dy;
        moving->frames--;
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
