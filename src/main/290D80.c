#include "common.h"
#include "gs.h"
#pragma oldas
/* G: 8 */

typedef struct {
    s32 unk0;
    s32 next;
    s32 z;
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 title;
} Window;
typedef struct {
    s16 x;
    s16 y;
    u16 held;
    u16 buttons;
    u16 released;
    u16 pad[3];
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

extern Window dbgWindows[];
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern u8 dbgKey;
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);
extern s32 dbgWidgetsPointer(s32, s32, Window *);
extern void dbgWidgetsKey(u8, Window *);
extern void dbgMenusTrack(s32, s32, Window *);
extern void dbgMenusPopup(s32, s32, Window *);

/* Give the pointer and the keys to the topmost window that wants them. */
void dbgWindowsInput(void) {
    s32 i;
    s32 next;
    s32 hit;
    Window *w;

    i = 1;
    if (dbgDragWindow != 0) {
        if (!(dbgPointer.held & 1)) {
            dbgDragWindow = 0;
        } else {
            dbgWindowDrag(dbgDragWindow, dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight);
            return;
        }
        dbgDragWindow = 0;
    }
    do {
        next = dbgWindows[i].next;
        w = &dbgWindows[i];
        if ((w->flags & 5) == 4) {
            w->flags |= 2;
            if (!(w->flags & 8)) {
                if (dbgPointInRect(w->x, w->y, w->w, w->h, dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight) != 0) {
                    hit = dbgWidgetsPointer(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    dbgMenusTrack(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    if (hit != 0 && dbgPointer.released != 0) {
                        dbgMenusPopup(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    }
                    dbgWidgetsKey(dbgKey, w);
                    return;
                }
            }
            if (w->title != 0) {
                if (dbgPointInRect(w->x, w->y - 1, w->w, 1, dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight) != 0) {
                    dbgWindowTitleClick(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    return;
                }
            }
            w->flags &= ~2;
        }
        i = next;
    } while (next != -1);
}

/* G: 8 */

extern s32 dbgCursorTbp;
extern s32 dbgCursorCbp;
extern s32 dbgPointerMaxX;
extern s32 dbgPointerMaxY;

u64 *dbgCursorDraw(u64 *p, s32 x, s32 y) {
    u32 *w = (u32 *) p;

    x -= (dbgPointerMaxX >> 1) - 0x800;
    y = (y >> 1) - ((dbgPointerMaxY >> 1) - 0x800);
    p[0] = 0x1000000000000008UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = GS_SET_TEX0(dbgCursorTbp, 1, 0x14, 10, 10, 1, 1, dbgCursorCbp, 2, 0, 0, 1);
    p[5] = 6;
    p[6] = 0;
    p[7] = 0x14;
    p[8] = 0x8000000000UL;
    p[9] = 0x3B;
    p[10] = 0x3000040000UL;
    p[11] = 8;
    p[12] = 0x44;
    p[13] = 0x42;
    p[14] = 0x3040B;
    p[15] = 0x7F;
    p[16] = 1;
    p[17] = 0x1A;
    p[18] = 0x40AB400000000001UL;
    p[19] = 0x4343;
    w[40] = 0;
    w[41] = 0;
    w[42] = 0;
    w[43] = 0;
    w[44] = x << 4;
    w[45] = y << 4;
    w[46] = 0xFFFFFF;
    w[47] = 0;
    w[48] = 0xF0;
    w[49] = 0xB0;
    w[50] = 0;
    w[51] = 0;
    w[52] = (x + 0x10) << 4;
    w[53] = (y + 0xC) << 4;
    w[54] = 0xFFFFFF;
    w[55] = 0;
    return p + 28;
}
