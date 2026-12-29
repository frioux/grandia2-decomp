#include "common.h"
/* G: 8 */

typedef struct {
    s32 unk0[3];
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Window;
typedef struct {
    u16 unk0[3];
    u16 buttons;
    u16 pad[4];
} Mouse;
extern Mouse dbgPointer;
extern u16 dbgPointerPressed[];
extern Window *dbgDragWindow;
extern s32 dbgDragX;
extern s32 dbgDragY;
extern void dbgWindowRaise(Window *);

void dbgWindowTitleClick(s32 index, s32 arg, Window *w) {
    if ((dbgPointerPressed[0] & 1) && (dbgDragWindow == 0)) {
        if ((w->flags & 0x10) && (index == ((w->x + w->w) - 1))) {
            if (w->flags & 8) {
                w->flags &= ~8;
            } else {
                w->flags |= 8;
            }
        } else {
            dbgDragX = index;
            dbgDragY = arg;
            dbgDragWindow = w;
            dbgWindowRaise(w);
        }
    }
}

void dbgWindowDrag(Window *win, s32 x, s32 y) {
    s32 nx, ny;

    if ((win->flags & 5) != 4 || dbgPointer.buttons == 0) {
        dbgDragWindow = 0;
        return;
    }
    if (dbgDragX == x && dbgDragY == y) {
        return;
    }
    nx = win->x + (x - dbgDragX);
    if (nx > 0 && (u32)(nx + win->w) < 0x50) {
        win->x = nx;
        dbgDragX = x;
    }
    ny = win->y + (y - dbgDragY);
    if (ny >= 3 && (u32)(ny + win->h) < 0x1E) {
        win->y = ny;
        dbgDragY = y;
    }
}
