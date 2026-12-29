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

void dbgWindowSetLayer(E *w, s32 priority) {
    u32 size = sizeof(E);
    u32 id;
    E *n;
    E *p;
    s32 i;

    id = ((u32) w - (u32) dbgWindows) / size;
    i = w->next;
    n = &dbgWindows[i];
    p = &dbgWindows[w->prev];
    n->prev = w->prev;
    p->next = w->next;
    i = 0;
    if (w->z < priority) {
        i = w->next;
    }
    w->z = priority;
    while (priority >= dbgWindows[i].z) {
        i = dbgWindows[i].next;
    }
    w->prev = dbgWindows[i].prev;
    dbgWindows[i].prev = id;
    w->next = i;
    dbgWindows[w->prev].next = id;
}
