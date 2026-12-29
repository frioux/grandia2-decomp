#include "common.h"
/* G: 8 */

typedef struct W {
    s32 type;
    struct O *owner;
    s32 x, y, w, h;
    s32 unk18, unk1C;
    s32 flags;
    s32 action;
    s32 unk28;
    void (*hook)(struct W *);
} W;
struct O {
    s32 unk0[4];
    s32 x, y;
};
extern s16 dbgPointer[];
extern s32 dbgCellWidth, dbgCellHeight;
extern s32 dbgPointInRect(s32, s32, s32, s32, s32, s32);

void dbgWidgetRelease(W *w) {
    if (dbgPointer[2] & 1) {
        return;
    }
    w->flags &= ~0x80;
    if (dbgPointInRect(w->x, w->y, w->w, w->h, dbgPointer[0] / dbgCellWidth - w->owner->x, dbgPointer[1] / dbgCellHeight - w->owner->y)) {
        if (w->type == 2) {
            w->flags ^= 4;
        }
        if (w->hook != 0) {
            w->hook(w);
        }
    }
    if (w->action == 0) {
        w->flags ^= 2;
    }
}

/* G: 8 */

typedef struct  {
    s32 unk0[4];
    s32 x;
    s32 y;
} Window;
typedef struct Widget {
    s32 type;
    Window *window;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    char *text;
    struct Image *image;
    s32 flags;
    s32 line;
    s32 enabled;
    void (*action)(struct Widget *);
    void *target;
    s32 unk34[2];
    s32 top;
} Widget;
typedef struct  {
    u8 unk0[0x18];
    s32 dx;
    s32 dy;
    u32 w;
    u8 unk24[0x20];
    s32 unk44;
} Menu;
extern s16 dbgPointerY[];
extern s32 dbgCellHeight;
extern s32 dbgHoldCount;
extern void dbgMenuOpen(Menu *);
extern void dbgSliderPress(Widget *);

void dbgWidgetPress(Widget *w) {
    s32 line;
    if (w->enabled == 0) {
        return;
    }
    if (w->type == 1) {
        Menu *menu = w->target;
        menu->dx = ((w->w < menu->w) ? ((w->w >> 1) - (menu->w >> 1)) : ((menu->w >> 1) - (w->w >> 1))) + w->x;
        menu->dy = w->y;
        menu->unk44 = 1;
        dbgMenuOpen(menu);
        return;
    } else
        if (w->type == 5) {
        dbgSliderPress(w);
        return;
    } else
        if (w->type == 6) {
        w->flags |= 0x80;
        line = ((w->top + (dbgPointerY[0] / dbgCellHeight)) - w->window->y) - w->y;
        if (w->line != line) {
            w->line = line;
            dbgHoldCount = 0;
            return;
        }
        if (dbgHoldCount < 0x11) {
            dbgHoldCount = 0x11;
            if (w->action != 0) {
                w->action(w);
            }
            return;
        }
        dbgHoldCount = 0;
    } else {
        w->flags = (w->flags | 0x80) ^ 2;
    }
}
