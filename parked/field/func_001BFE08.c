/* Score 575: same size; the registers of the first index and panel pointer are one lower than on the disc, and the layout fields load in another order. */
#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;
extern u16 D_002397EC;
extern MenuWindow D_002423B0[];

static inline void SetWindow(MenuWindow *window, f32 y, s32 width, s32 height, f32 x) {
    window->width = width;
    window->height = height;
    window->x = x;
    window->y = y;
}

/* hides the windows, then sets up those of the screen about to open */
void func_001BFE08(void) {
    MovingWindow *panel = D_0023848C;
    s32 first = 0;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 8; i++, panel++) {
        panel->window.unk0 = 0;
    }
    if (D_002397EC == 0xFFFF) {
        return;
    }
    panel = D_0023848C;
    switch (D_002397EC & 0xF000) {
    case 0x6000:
        first += 3;
    case 0x5000:
        first += 3;
    case 0x4000:
        first += 2;
    case 0x3000:
        first += 5;
    case 0x2000:
        first += 3;
    case 0x1000:
        first += 1;
    case 0:
        break;
    }
    switch (D_002397EC & 0xF000) {
    case 0:
        count = 1;
        break;
    case 0x2000:
        count = 5;
        break;
    case 0x1000:
    case 0x4000:
    case 0x5000:
        count = 3;
        break;
    case 0x3000:
    case 0x6000:
        count = 2;
        break;
    }
    for (i = 0; i < count; i++, panel++) {
        panel->window.unk0 = 2;
        panel->window.pri = -32.0f;
        panel->window.alpha = 0.0f;
        SetWindow(&panel->window, D_002423B0[first + i].y, D_002423B0[first + i].width, D_002423B0[first + i].height,
                  D_002423B0[first + i].x);
        panel->dx = 0.0f;
        panel->dy = 0.0f;
        panel->frames = 0;
    }
}
