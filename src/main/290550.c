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
