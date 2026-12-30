/* Debug menus: drawing, tracking the pointer, measuring. */
#include "common.h"
#include "dbg.h"

/* G: 8 */

extern char D_00401968[16];
extern char D_00401970[4];
extern char D_00401978[16];
extern char D_00401980[16];
extern u32 strlen(const char *);

void dbgMenusInit(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgMenus[i].box = 0;
    }
}

void dbgMenuDraw(DbgMenu *m) {
    char line[0x60];
    char blank[0x60];
    char *arrow = D_00401968;
    char *off = D_00401980;
    s32 column = 1;
    s32 indent;
    s32 i;
    s32 row, x, y;

    for (i = 0; i < m->count; i++) {
        if (m->labels[i][0] == 9) {
            column = 3;
        }
    }
    x = m->window->x + m->dx;
    y = m->window->y + m->dy;
    m->box->y = y;
    m->box->x = x;
    m->box->w = m->width;
    m->box->h = m->height;
    indent = m->top >> 1;
    for (i = 0; i < m->width; i++) {
        line[i] = '-';
        blank[i] = ' ';
    }
    line[i] = 0;
    blank[i] = 0;
    if ((m->type & 3) == 1) {
        u32 length = strlen(m->title) + 2;

        dbgWindowPrint(m->box, ((m->width - length) >> 1) + 1, indent, m->title, 7);
        dbgWindowPrint(m->box, 0, m->top, line, 7);
    } else {
        strlen(m->labels[0]);
    }
    indent = 1;
    if ((m->type & 3) == 2) {
        indent = 0;
    }
    i = 0;
    if (i < m->count) {
        for (row = 0; i < m->count; i++, row++) {
            if (m->labels[i][0] == 1) {
                dbgWindowPrint(m->box, 0, m->top + row, line, 7);
            } else if (m->items[i] & 2) {
                dbgWindowPrint(m->box, column, m->top + indent + row, m->labels[i] + (column != 1), 1);
                if (m->items[i] & 0x10) {
                    dbgWindowPrint(m->box, m->width - 2, m->top + indent + row, arrow, 1);
                }
            } else {
                if (m->items[i] & 1) {
                    dbgWindowPrint(m->box, 0, m->top + indent + row, blank, 0xC);
                }
                dbgWindowPrint(m->box, column, m->top + indent + row, m->labels[i] + (column != 1), 7);
                if (m->items[i] & 0x10) {
                    dbgWindowPrint(m->box, m->width - 2, m->top + indent + row, arrow, 7);
                }
                if (m->items[i] & 4) {
                    dbgWindowPrint(m->box, 1, m->top + indent + row, D_00401970, 7);
                }
                x = m->items[i] & 0xC0;
                if (x) {
                    char *on = D_00401978;
                    dbgWindowPrint(m->box, m->width - 4, m->top + indent + row,
                    (m->items[i] & 0x40) ? on : off, 7);
                }
            }
        }
    }
}

void dbgMenusDraw(s32 owner) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if ((s32)dbgMenus[i].box == owner) {
            dbgMenuDraw(&dbgMenus[i]);
        }
    }
}

/* Run the open menus: close one the pointer left, or finish a chosen entry. */
void dbgMenusUpdate(void) {
    s32 i;
    s32 j;

    if (dbgMenuTracking != 0) {
        for (i = 0x7F; i >= 0; i--) {
            if (dbgMenus[i].box != 0 && (*dbgMenus[i].items & 0x20)) {
                if (dbgPointInRect(0, 0, dbgMenus[i].box->w, dbgMenus[i].box->h,
                                  dbgPointer.x / dbgCellWidth - dbgMenus[i].box->x,
                                  dbgPointer.y / dbgCellHeight - dbgMenus[i].box->y) == 0) {
                    for (j = 0; j < dbgMenus[i].count; j++) {
                        if (!((dbgMenus[i].items[j] & 0x10) && dbgMenus[i].selected == j)) {
                            dbgMenus[i].items[j] &= ~1;
                        }
                    }
                    if (!(dbgPointer.held & dbgMenus[i].buttons)) {
                        *dbgMenus[i].items &= ~0x20;
                        dbgWindowHide(dbgMenus[i].box);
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
                    dbgWindowHide(dbgMenus[i].box);
                    if (dbgMenus[i].chosen != 0) {
                        dbgMenus[i].chosen(&dbgMenus[i]);
                    }
                }
                break;
            }
        }
    }
}

void dbgMenuTrack(DbgMenu *m) {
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
            dbgWindowHide(m->box);
        }
        return;
    }
    row = dbgPointer.y / dbgCellHeight - m->box->y;
    if (m->top != 0) {
        row -= 2;
    }
    for (i = 0; i < m->count; i++) {
        m->items[i] &= ~1;
    }
    n = m->selected;
    if (n >= 0 && n != row && (m->items[n] & 0x10)) {
        DbgMenu *sub = m->submenus[n];

        if (*sub->items & 0x20) {
            *sub->items &= ~0x20;
            dbgWindowHide(m->submenus[m->selected]->box);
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

/* Put a menu's box beside its parent and show it. */
void dbgMenuOpen(DbgMenu *menu) {
    DbgWindow *box;
    DbgWindow *parent;
    s32 i;
    s32 x;
    s32 y;

    if (dbgMenuTracking == 0) {
        return;
    }
    for (i = 0; i < menu->count; i++) {
        menu->items[i] &= ~1;
    }
    parent = menu->window;
    box = menu->box;
    x = parent->x + menu->dx;
    y = parent->y + menu->dy;
    box->x = x;
    box->y = y;
    box->w = menu->width;
    box->h = menu->height;
    dbgWindowShow(box);
    *menu->items |= 0x20;
    menu->selected = -1;
}

void dbgMenuMeasure(u32 *w, u32 *h, u32 *top, DbgMenu *m) {
    char *title;
    u32 width;
    u32 length;
    u32 rows;
    s32 tab;
    s32 i;
    if ((m->type & 3) == 1) {
        title = m->title;
    } else {
        title = *m->labels;
    }
    width = strlen(title) + 2;
    do {
    } while (0);
    tab = 0;
    for (i = 0; i < m->count; i++) {
        if ((u8) m->labels[i][0] == 9) {
            tab = 1;
        }
    }
    for (i = 0; i < m->count; i++) {
        u32 n = strlen(m->labels[i]);

        length = n + 2;
        if (tab) {
            length = n + 3;
        }
        if (m->items[i] & 0xC0) {
            length += 4;
        } else if (m->items[i] & 0x10) {
            length += 2;
        }
        width = (width < length) ? length : width;
    }
    if ((m->type & 3) == 2) {
        *top = 0;
    }
    rows = m->count + *top + (*top != 0);
    *w = (width < *w) ? *w : width;
    *h = (rows < *h) ? *h : rows;
}

void dbgMenuLayout(s32 *x, s32 b, s32 *y, DbgMenu *m) {
    s32 i;

    dbgMenuMeasure(x, b, y, m);
    for (i = 0; i < m->count; i++) {
        if (m->items[i] & 0x10) {
            DbgMenu *s = m->submenus[i];

            s->dx = m->dx + *x - 1;
            s->dy = m->dy + *y + i;
            dbgMenuLayout((s32 *)&s->width, (s32)&s->height, (s32 *)&s->top, s);
        }
    }
}

/* opens a hidden window for the menu and its submenus and binds them to a parent */
void dbgMenuAttach(s32 window, s32 x, s32 y, s32 w, s32 top, DbgMenu *m, s32 mode) {
    s32 h;
    s32 i;

    m->type = mode;
    h = top;
    dbgMenuMeasure((u32 *)&w, (u32 *)&h, (u32 *)&top, m);
    m->box = dbgWindowOpen(x, y, w, h, 4, 0);
    m->dx = x;
    m->dy = y;
    m->width = w;
    m->height = h;
    m->top = top;
    m->window = (DbgWindow *)window;
    *(u16 *)&m->unk38 = 0;
    for (i = 0; i < m->count; i++) {
        if (m->items[i] & 0x10) {
            dbgMenuAttach((s32)m->box, w - 1, (top + i) + (top != 0), 0, 0, m->submenus[i], 2);
            *(u16 *)&m->submenus[i]->unk38 = ((*(u16 *)&m->unk38 & 0xF) + (i << 8)) + 1;
        }
    }
}
/* takes a free menu slot (box == 0), fills it in and returns it */
s32 dbgMenuAlloc(char *title, u8 **labels, s32 *items, s32 count, s32 width, s32 height, s32 type,
                 void (*chosen)(DbgMenu *)) {
    u32 w;
    u32 *wp;
    u32 h;
    s32 i;

    for (i = 0x7F; i >= 0 && dbgMenus[i].box != 0; i--) {}
    w = width;
    h = height;
    dbgMenus[i].type = type;
    dbgMenus[i].title = title;
    dbgMenus[i].labels = labels;
    dbgMenus[i].items = items;
    dbgMenus[i].count = count;
    dbgMenus[i].window = 0;
    dbgMenus[i].submenus = 0;
    wp = &w;
    dbgMenuMeasure(wp, &h, (u32 *)&height, &dbgMenus[i]);
    dbgMenus[i].dx = 0;
    dbgMenus[i].dy = 0;
    dbgMenus[i].width = w;
    dbgMenus[i].box = (DbgWindow *)0xFFFFFFFF;
    dbgMenus[i].height = h;
    dbgMenus[i].top = 1;
    dbgMenus[i].chosen = chosen;
    dbgMenus[i].unk38 = 0;
    return (s32)&dbgMenus[i];
}
