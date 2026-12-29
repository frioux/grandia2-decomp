#include "common.h"

/* G: 8 */

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Owner;

typedef struct {
    s32 type;
    Owner *owner;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    u8 pad18[8];
    s32 flags;
    s32 at;
    u8 pad28[0x14];
    s32 value;
} Widget;

typedef struct {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6;
    u16 pressed;
    u16 unkA;
    u16 unkC;
} Pad;

extern Widget dbgWidgets[];
extern Pad dbgPointer;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 dbgHoldCount;
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);
extern void dbgSliderDrag(Widget *);

/* Keep the widgets that are being held down up to date. */
void dbgWidgetsUpdate(void) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (dbgWidgets[i].owner != 0 && (dbgWidgets[i].flags & 0x80)) {
            if (dbgWidgets[i].type == 5) {
                if (dbgPointer.held & 1) {
                    dbgSliderDrag(&dbgWidgets[i]);
                } else {
                    dbgWidgets[i].flags = (dbgWidgets[i].flags & ~0x80) ^ 2;
                }
            } else if (dbgWidgets[i].type == 6) {
                if (!(dbgPointer.held & 1)) {
                    dbgWidgets[i].flags &= ~0x80;
                    break;
                }
                if (dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h,
                                  dbgPointer.x / dbgCellWidth - dbgWidgets[i].owner->x,
                                  dbgPointer.y / dbgCellHeight - dbgWidgets[i].owner->y) != 0) {
                    s32 at = dbgWidgets[i].value + dbgPointer.y / dbgCellHeight - dbgWidgets[i].owner->y - dbgWidgets[i].y;

                    if (dbgWidgets[i].at != at) {
                        dbgWidgets[i].at = at;
                        dbgHoldCount = 0;
                    }
                }
            } else {
                if (dbgPointInRect(dbgWidgets[i].x, dbgWidgets[i].y, dbgWidgets[i].w, dbgWidgets[i].h,
                                  dbgPointer.x / dbgCellWidth - dbgWidgets[i].owner->x,
                                  dbgPointer.y / dbgCellHeight - dbgWidgets[i].owner->y) == 0) {
                    dbgWidgets[i].flags = (dbgWidgets[i].flags & ~0x80) ^ 2;
                }
            }
        }
    }
    dbgHoldCount++;
}
