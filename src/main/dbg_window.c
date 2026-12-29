/* The debug user interface: the packet, the list of windows, drawing them and giving them input. */
#include "common.h"
#include "dbg.h"
#include "gs.h"

#pragma oldas
/* G: 8 */

DbgQuad *dbgPacketBegin(DbgQuad *p) {
    p[0].lo = 0x1000000000000002;
    p[0].hi = 0xE;
    p[1].lo = 0;
    p[1].hi = 0x3F;
    p[2].lo = 0x40100006A9300000;
    p[2].hi = 6;
    return p + 3;
}

s32 dbgUiUpdate(s32 arg0, s8 arg1) {
    s32 temp_v0;

    dbgKey = arg1;
    dbgPacket = arg0;
    dbgPacket = (s32)dbgPacketBegin((DbgQuad *)dbgPacket);
    dbgWindowsInput();
    dbgWidgetsUpdate();
    dbgMenusUpdate();
    dbgWindowsDraw();
    temp_v0 = (s32)dbgPacketEnd((DbgQuad *)dbgPacket);
    dbgPacket = temp_v0;
    return (s32) (temp_v0 - arg0) >> 4;
}

void dbgUiInit(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    dbgScreenWidth = arg0;
    dbgScreenHeight = arg1;
    dbgWindowsInit();
    dbgWidgetsInit();
    dbgMenusInit();
    dbgFontInit(arg2, arg3);
}

void dbgWindowsInit(void) {
    s32 i;

    if (dbgScreenWidth == 0x280) {
        dbgCellWidth = 8;
    } else {
        dbgCellWidth = 4;
    }
    if (dbgScreenHeight == 0x1C0) {
        dbgCellHeight = 0x20;
    } else {
        dbgCellHeight = 8;
    }
    dbgWindowCount = 0;
    for (i = 0; i < 0x40; i++) {
        dbgWindowLayers[i] = 0;
    }
    for (i = 0; i < 0x40; i++) {
        dbgWindows[i].next = 0;
        dbgWindows[i].prev = 0;
        dbgWindows[i].layer = 0;
        dbgWindows[i].flags = 0;
    }
    dbgWindows[0].flags = 4;
    dbgWindows[1].layer = 0x3F;
    dbgWindows[0].next = 1;
    dbgWindows[1].flags = 0;
    dbgWindows[1].prev = 0;
    dbgWindows[1].next = -1;
    dbgWindows[0].prev = -1;
    dbgWindows[0].x = 0;
    dbgWindows[0].y = 0;
    dbgWindows[0].w = dbgScreenWidth / dbgCellWidth;
    dbgWindows[0].h = dbgScreenHeight / dbgCellHeight;
    dbgWindows[0].title = 0;
}

/* Open a window in a layer of the list. */
DbgWindow *dbgWindowOpen(s32 x, s32 y, s32 w, s32 h, s32 z, char *title) {
    s32 n;
    s32 head;

    for (n = 2; n < 0x41 && (dbgWindows[n].flags & 4); n++) {
    }
    if (n >= 0x41 || z >= 0x41) {
        return 0;
    }
    head = dbgWindowLayers[z];
    dbgWindows[n].layer = z;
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

void dbgWindowClose(DbgWindow *window) {
    s32 index;
    s32 i;
    s32 n;
    s32 prev;

    for (i = 0; i < 0x40; i++) {
        if (window == &dbgWindows[i]) {
            break;
        }
    }
    index = ((u32) window - (u32) dbgWindows) / sizeof(DbgWindow);
    i = index;
    dbgWindows[index].flags = 0;
    prev = dbgWindows[index].prev;
    n = dbgWindows[index].next;
    dbgWindows[prev].next = n;
    dbgWindows[n].prev = prev;
    n = dbgWindows[index].layer;
    dbgWindowLayers[n] = prev;
    for (n++; index == dbgWindowLayers[n] && n < 0x40; n++) {
        dbgWindowLayers[n] = prev;
    }
    dbgWindows[i].layer = 0;
    if (index == dbgDrawNext) {
        dbgDrawNext = dbgWindows[i].next;
    }
    dbgWindowCount--;
}

u64 *dbgBoxSetup(u64 *p) {
    u64 lo, hi;

    lo = dbgFontTbp | 0x29320000 | ((u64)1 << 62);
    hi = ((u64)dbgFontCbp << 37) | ((u64)0xD << 31);
    p[0] = 0x1000000000000002;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = lo | hi | ((u64)1 << 52);
    p[5] = 6;
    return p + 6;
}

u64 *dbgDrawBox(u64 *packet, s32 x, s32 y, s32 w, s32 h, u8 r, u8 g, u8 b) {
    s32 x1 = x + (0x800 - (dbgScreenWidth >> 1));
    s32 y1 = (y >> 1) + (0x800 - (dbgScreenHeight >> 2));
    s32 x2 = (x1 + w) << 4;
    s32 y2 = (y1 + (h >> 1)) << 4;
    packet[0] = 0x1000000000000003UL;
    packet[1] = 0xE;
    packet[2] = 0x5900000064UL;
    packet[3] = 0x42;
    packet[4] = 0x30000;
    packet[5] = 0x47;
    packet[6] = 1;
    packet[7] = 0x1A;
    packet[8] = 0x40A3400000000001UL;
    packet[9] = 0x4141;
    ((u32 *) packet)[20] = 0xFF;
    ((u32 *) packet)[21] = 0x40;
    ((u32 *) packet)[22] = 0x20;
    ((u32 *) packet)[23] = 0x80;
    x1 <<= 4;
    y1 <<= 4;
    ((u32 *) packet)[24] = x1;
    ((u32 *) packet)[25] = y1;
    ((u32 *) packet)[28] = r;
    ((u32 *) packet)[29] = g;
    ((u32 *) packet)[30] = b;
    ((u32 *) packet)[31] = 0x3F;
    ((u32 *) packet)[32] = x2;
    ((u32 *) packet)[26] = 0xFFFFFF;
    ((u32 *) packet)[27] = 0;
    ((u32 *) packet)[33] = y2;
    ((u32 *) packet)[34] = 0xFFFFFF;
    ((u32 *) packet)[35] = 0;
    return packet + 18;
}

void dbgWindowDraw(DbgWindow *e) {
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

void dbgWindowSetLayer(DbgWindow *w, s32 priority) {
    u32 size = sizeof(DbgWindow);
    u32 id;
    DbgWindow *n;
    DbgWindow *p;
    s32 i;

    id = ((u32) w - (u32) dbgWindows) / size;
    i = w->next;
    n = &dbgWindows[i];
    p = &dbgWindows[w->prev];
    n->prev = w->prev;
    p->next = w->next;
    i = 0;
    if (w->layer < priority) {
        i = w->next;
    }
    w->layer = priority;
    while (priority >= dbgWindows[i].layer) {
        i = dbgWindows[i].next;
    }
    w->prev = dbgWindows[i].prev;
    dbgWindows[i].prev = id;
    w->next = i;
    dbgWindows[w->prev].next = id;
}

void dbgWindowShow(DbgWindow *w) {
    dbgWindowSetLayer(w, 4);
    w->flags &= ~1;
}

void dbgWindowHide(DbgWindow *w) {
    w->flags = (w->flags | 1) & ~2;
}

void dbgWindowRaise(DbgWindow *o) {
    dbgWindowSetLayer(o, o->layer);
}

DbgWindow *dbgWindowGetRoot(void) {
    return dbgWindows;
}

void dbgWindowTitleClick(s32 index, s32 arg, DbgWindow *w) {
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

void dbgWindowDrag(DbgWindow *win, s32 x, s32 y) {
    s32 nx, ny;

    if ((win->flags & 5) != 4 || dbgPointer.unk6 == 0) {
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

/* Give the pointer and the keys to the topmost window that wants them. */
void dbgWindowsInput(void) {
    s32 i;
    s32 next;
    s32 hit;
    DbgWindow *w;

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
        next = dbgWindows[i].prev;
        w = &dbgWindows[i];
        if ((w->flags & 5) == 4) {
            w->flags |= 2;
            if (!(w->flags & 8)) {
                if (dbgPointInRect(w->x, w->y, w->w, w->h, dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight) != 0) {
                    hit = dbgWidgetsPointer(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    dbgMenusTrack(dbgPointer.x / dbgCellWidth, dbgPointer.y / dbgCellHeight, w);
                    if (hit != 0 && dbgPointer.pressed != 0) {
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
