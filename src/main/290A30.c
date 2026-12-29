#include "common.h"
/* G: 8 */

typedef struct E {
    s32 next, prev, z, flags;
    s32 x, y, w, h;
    s32 title;
} E;
extern E dbgWindows[];
extern u8 dbgFoldMark[];
extern s32 dbgPacket, dbgCellWidth, dbgCellHeight;
extern s32 dbgBoxSetup(s32);
extern s32 dbgDrawBox(s32, s32, s32, s32, s32, s32, s32, s32);
extern void dbgWindowPrint(E *, s32, s32, s32, s32);
extern void dbgMenusDraw(E *);
extern void dbgWidgetsDraw(E *);

void dbgWindowDraw(E *e) {
    if (e != dbgWindows) {
        dbgPacket = dbgBoxSetup(dbgPacket);
        if (e->title != 0) {
            dbgPacket = dbgDrawBox(dbgPacket, e->x * dbgCellWidth, e->y * dbgCellHeight - dbgCellHeight, e->w * dbgCellWidth, dbgCellHeight, 0, 0xAA, 0x78);
        }
        if (!(e->flags & 8)) {
            dbgPacket = dbgDrawBox(dbgPacket, e->x * dbgCellWidth, e->y * dbgCellHeight, e->w * dbgCellWidth, e->h * dbgCellHeight, 0, 0x3C, 0xAA);
        }
    }
    if (e->title != 0) {
        dbgWindowPrint(e, 0, -1, e->title, 7);
        if (e->flags & 0x10) {
            dbgWindowPrint(e, e->w - 1, -1, (s32)dbgFoldMark, 7);
        }
    }
    if (!(e->flags & 8)) {
        dbgMenusDraw(e);
        dbgWidgetsDraw(e);
    }
}
