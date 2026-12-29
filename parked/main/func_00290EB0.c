/* score 300: the disc loads the next field through another copy of the address. */
#include "common.h"
#pragma oldas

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

extern Window dbgWindows[];
extern s16 dbgPointer[];
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern u8 dbgKey;
extern Window *dbgDragWindow;
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);
extern void dbgWindowTitleClick(s32, s32, Window *);
extern void dbgWindowDrag(Window *, s32, s32);
extern s32 dbgWidgetsPointer(s32, s32, Window *);
extern void dbgWidgetsKey(u8, Window *);
extern void dbgMenusTrack(s32, s32, Window *);
extern void dbgMenusPopup(s32, s32, Window *);
/* G: 8 */

/* Give the pointer and the keys to the topmost window that wants them. */
void dbgWindowsInput(void) {
    s32 i;
    s32 next;
    s32 hit;

    i = 1;
    if (dbgDragWindow != 0) {
        if (!((u16) dbgPointer[2] & 1)) {
            dbgDragWindow = 0;
        } else {
            dbgWindowDrag(dbgDragWindow, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight);
            return;
        }
        dbgDragWindow = 0;
    }
    do {
        Window *w = &dbgWindows[i];

        next = w->next;
        if ((w->flags & 5) == 4) {
            w->flags |= 2;
            if (!(w->flags & 8)) {
                if (dbgPointInRect(w->x, w->y, w->w, w->h, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight) != 0) {
                    hit = dbgWidgetsPointer(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    dbgMenusTrack(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    if (hit != 0 && (u16) dbgPointer[4] != 0) {
                        dbgMenusPopup(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    }
                    dbgWidgetsKey(dbgKey, w);
                    return;
                }
            }
            if (w->title != 0) {
                if (dbgPointInRect(w->x, w->y - 1, w->w, 1, dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight) != 0) {
                    dbgWindowTitleClick(dbgPointer[0] / dbgCellWidth, dbgPointer[1] / dbgCellHeight, w);
                    return;
                }
            }
            w->flags &= ~2;
        }
        i = next;
    } while (next != -1);
}
