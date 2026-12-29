/* score 195: register numbering around the index computation. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 title;
} Window;
extern Window dbgWindows[];
extern s32 dbgWindowLayers[];
extern s32 dbgWindowCount;
extern s32 dbgDrawNext;

void dbgWindowClose(Window *window) {
    s32 index;
    s32 i;
    s32 next;
    s32 prev;
    s32 z;
    for (i = 0; i < 0x40; i++) {
        if (window == (&dbgWindows[i])) {
            break;
        }
    }
    index = (((u32) window) - ((u32) dbgWindows)) / (sizeof(Window));
    dbgWindows[index].flags = 0;
    prev = dbgWindows[index].prev;
    next = dbgWindows[index].next;
    dbgWindows[prev].next = next;
    dbgWindows[next].prev = prev;
    z = dbgWindows[index].z;
    dbgWindowLayers[z] = prev;
    for (z++; (index == dbgWindowLayers[z]) && (z < 0x40); z++) {
        dbgWindowLayers[z] = prev;
    }
    dbgWindows[index].z = 0;
    if (index == dbgDrawNext) {
        do {
            dbgDrawNext = dbgWindows[index].next;
        }
        while (0);
    }
    dbgWindowCount--;
}
