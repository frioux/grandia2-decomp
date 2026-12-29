#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    u32 w;
    u32 h;
} Parent;

typedef struct Menu {
    u8 pad0[0x8];
    s32 *items;
    s32 count;
    u8 pad10[4];
    Parent *parent;
    s32 dx;
    s32 dy;
    s32 w;
    s32 h;
    s32 unk28;
    s32 type;
    struct Menu **submenus;
    void (*chosen)(struct Menu *);
    u8 pad38[4];
    s32 timer;
    s32 selected;
    s32 buttons;
} Menu;

typedef struct {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6[4];
} Pad;

extern Menu dbgMenus[];
extern void dbgMenuDraw(Menu *);

void dbgMenusDraw(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if ((s32)dbgMenus[i].parent == owner) {
            dbgMenuDraw(&dbgMenus[i]);
        }
    }
}

/* G: 8 */

extern Pad dbgPointer;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 dbgMenuTracking;
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);
extern void dbgWindowHide(Parent *);
extern void dbgMenuOpen(Menu *);

/* Run the open menus: close one the pointer left, or finish a chosen entry. */
void dbgMenusUpdate(void) {
    s32 i;
    s32 j;

    if (dbgMenuTracking != 0) {
        for (i = 0x7F; i >= 0; i--) {
            if (dbgMenus[i].parent != 0 && (*dbgMenus[i].items & 0x20)) {
                if (dbgPointInRect(0, 0, dbgMenus[i].parent->w, dbgMenus[i].parent->h,
                                  dbgPointer.x / dbgCellWidth - dbgMenus[i].parent->x,
                                  dbgPointer.y / dbgCellHeight - dbgMenus[i].parent->y) == 0) {
                    for (j = 0; j < dbgMenus[i].count; j++) {
                        if (!((dbgMenus[i].items[j] & 0x10) && dbgMenus[i].selected == j)) {
                            dbgMenus[i].items[j] &= ~1;
                        }
                    }
                    if (!(dbgPointer.held & dbgMenus[i].buttons)) {
                        *dbgMenus[i].items &= ~0x20;
                        dbgWindowHide(dbgMenus[i].parent);
                    }
                }
            }
        }
    } else {
        for (i = 0x7F; i >= 0; i--) {
            if (*dbgMenus[i].items & 0x100) {
                if (dbgMenus[i].timer & 2) {
                    dbgMenus[i].items[dbgMenus[i].selected] &= ~1;
                } else {
                    dbgMenus[i].items[dbgMenus[i].selected] |= 1;
                }
                if (--dbgMenus[i].timer == 0) {
                    {
                        s32 v = *dbgMenus[i].items & ~0x100;
                        *dbgMenus[i].items = v & ~0x20;
                    }
                    if (dbgMenus[i].items[dbgMenus[i].selected] & 0xC0) {
                        if (dbgMenus[i].items[dbgMenus[i].selected] & 0x40) {
                            dbgMenus[i].items[dbgMenus[i].selected] &= ~0x40;
                            dbgMenus[i].items[dbgMenus[i].selected] |= 0x80;
                        } else {
                            dbgMenus[i].items[dbgMenus[i].selected] &= ~0x80;
                            dbgMenus[i].items[dbgMenus[i].selected] |= 0x40;
                        }
                    }
                    dbgMenuTracking = 1;
                    dbgWindowHide(dbgMenus[i].parent);
                    if (dbgMenus[i].chosen != 0) {
                        dbgMenus[i].chosen(&dbgMenus[i]);
                    }
                }
                break;
            }
        }
    }
}

void dbgMenuTrack(Menu *m) {
    s32 row;
    s32 i;
    s32 n;

    if (dbgMenuTracking == 0) {
        return;
    }
    if ((dbgPointer.held & m->buttons) == 0) {
        n = m->selected;
        if (n >= 0 && !(m->items[n] & 0x12)) {
            dbgMenuTracking = 0;
            *m->items |= 0x100;
            m->timer = 0x10;
            return;
        }
        if (dbgMenuTracking != 0) {
            *m->items &= ~0x20;
            dbgWindowHide(m->parent);
        }
        return;
    }
    row = dbgPointer.y / dbgCellHeight - m->parent->y;
    if (m->unk28 != 0) {
        row -= 2;
    }
    for (i = 0; i < m->count; i++) {
        m->items[i] &= ~1;
    }
    n = m->selected;
    if (n >= 0 && n != row && (m->items[n] & 0x10)) {
        Menu *sub = m->submenus[n];

        if (*sub->items & 0x20) {
            *sub->items &= ~0x20;
            dbgWindowHide(m->submenus[m->selected]->parent);
        }
    }
    m->selected = row;
    if (row >= 0) {
        m->items[row] |= 1;
        if (m->items[row] & 0x10) {
            m->submenus[row]->buttons = m->buttons;
            dbgMenuOpen(m->submenus[row]);
        }
    }
}
