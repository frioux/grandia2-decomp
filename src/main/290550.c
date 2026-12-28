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
extern s32 D_01141ED0[];
extern s32 D_00401A58;

/* Open a window in a layer of the list. */
E *func_00290550(s32 x, s32 y, s32 w, s32 h, s32 z, s32 title) {
    s32 n;
    s32 head;

    for (n = 2; n < 0x41 && (dbgWindows[n].flags & 4); n++) {
    }
    if (n >= 0x41 || z >= 0x41) {
        return 0;
    }
    head = D_01141ED0[z];
    dbgWindows[n].z = z;
    dbgWindows[n].flags = 5;
    D_01141ED0[z] = n;
    z++;
    dbgWindows[n].next = dbgWindows[head].next;
    dbgWindows[head].next = n;
    dbgWindows[n].prev = head;
    dbgWindows[dbgWindows[n].next].prev = n;
    while (dbgWindows[n].prev == D_01141ED0[z] && z < 0x40) {
        D_01141ED0[z] = n;
        z++;
    }
    if (title != 0) {
        dbgWindows[n].flags |= 0x10;
        y++;
    }
    D_00401A58++;
    dbgWindows[n].x = x;
    dbgWindows[n].y = y;
    dbgWindows[n].w = w;
    dbgWindows[n].h = h;
    dbgWindows[n].title = title;
    return &dbgWindows[n];
}
