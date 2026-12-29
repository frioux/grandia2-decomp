#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 owner;
    u8 pad18[0x30];
} E;
extern E dbgMenus[];

void dbgMenusInit(void) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        dbgMenus[i].owner = 0;
    }
}

/* G: 8 */

typedef struct  {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Box;
typedef struct  {
    char *title;
    u8 **labels;
    s32 *items;
    s32 count;
    Box *window;
    Box *box;
    s32 dx;
    s32 dy;
    u32 width;
    s32 height;
    u32 top;
    u32 flags;
} Menu;
extern char D_00401968[16];
extern char D_00401970[4];
extern char D_00401978[16];
extern char D_00401980[16];
extern u32 strlen(const char *);
extern void dbgWindowPrint();

void dbgMenuDraw(Menu *m) {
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
    if ((m->flags & 3) == 1) {
        u32 length = strlen(m->title) + 2;

        dbgWindowPrint(m->box, ((m->width - length) >> 1) + 1, indent, m->title, 7);
        dbgWindowPrint(m->box, 0, m->top, line, 7);
    } else {
        strlen(m->labels[0]);
    }
    indent = 1;
    if ((m->flags & 3) == 2) {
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
