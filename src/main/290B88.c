#include "common.h"
/* G: 8 */

typedef struct {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x, y, w, h;
    s32 unk20;
} E;
extern E dbgWindows[];
extern s32 dbgDrawIndex, dbgDrawNext;
extern void dbgWindowDraw(E *);

void dbgWindowsDraw(void) {
    dbgDrawIndex = 0;
    dbgDrawNext = dbgWindows[0].next;
    if (dbgWindows[0].next != -1) {
        do {
            if ((dbgWindows[dbgDrawIndex].flags & 4) && !(dbgWindows[dbgDrawIndex].flags & 1)) {
                dbgWindowDraw(&dbgWindows[dbgDrawIndex]);
            }
            dbgDrawIndex = dbgDrawNext;
            dbgDrawNext = dbgWindows[dbgDrawNext].next;
        } while (dbgDrawNext != -1);
    }
}
