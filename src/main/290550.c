#include "common.h"

/* G: 8 */

typedef struct {
    s32 next;
    s32 prev;
    s32 z;
    s32 flags;
    s32 x, y, w, h;
    s32 title;
} E;

extern E dbgWindows[];
extern s32 dbgWindowLayers[];
extern s32 dbgWindowCount;

/* Open a window in a layer of the list. */
E *dbgWindowOpen(s32 x, s32 y, s32 w, s32 h, s32 z, s32 title) {
    s32 n;
    s32 head;

    for (n = 2; n < 0x41 && (dbgWindows[n].flags & 4); n++) {
    }
    if (n >= 0x41 || z >= 0x41) {
        return 0;
    }
    head = dbgWindowLayers[z];
    dbgWindows[n].z = z;
    dbgWindows[n].flags = 5;
    dbgWindowLayers[z] = n;
    z++;
    dbgWindows[n].next = dbgWindows[head].next;
    dbgWindows[head].next = n;
    dbgWindows[n].prev = head;
    dbgWindows[dbgWindows[n].next].prev = n;
    while (dbgWindows[n].prev == dbgWindowLayers[z] && z < 0x40) {
        dbgWindowLayers[z] = n;
        z++;
    }
    if (title != 0) {
        dbgWindows[n].flags |= 0x10;
        y++;
    }
    dbgWindowCount++;
    dbgWindows[n].x = x;
    dbgWindows[n].y = y;
    dbgWindows[n].w = w;
    dbgWindows[n].h = h;
    dbgWindows[n].title = title;
    return &dbgWindows[n];
}

extern s32 dbgDrawNext;

void dbgWindowClose(E *window) {
    s32 index;
    s32 i;
    s32 n;
    s32 prev;

    for (i = 0; i < 0x40; i++) {
        if (window == &dbgWindows[i]) {
            break;
        }
    }
    index = ((u32) window - (u32) dbgWindows) / sizeof(E);
    i = index;
    dbgWindows[index].flags = 0;
    prev = dbgWindows[index].prev;
    n = dbgWindows[index].next;
    dbgWindows[prev].next = n;
    dbgWindows[n].prev = prev;
    n = dbgWindows[index].z;
    dbgWindowLayers[n] = prev;
    for (n++; index == dbgWindowLayers[n] && n < 0x40; n++) {
        dbgWindowLayers[n] = prev;
    }
    dbgWindows[i].z = 0;
    if (index == dbgDrawNext) {
        dbgDrawNext = dbgWindows[i].next;
    }
    dbgWindowCount--;
}
