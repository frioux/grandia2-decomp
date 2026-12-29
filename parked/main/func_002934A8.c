/* score 2005: the disc keeps the address of one mark string in a saved register and picks the other marks with movz. */
#include "common.h"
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
    s32 column = 1;
    u8 indent;
    s32 half;
    s32 gap;
    s32 i;
    Box *window;
    Box *box;
    for (i = 0; i < m->count; i++) {
        if (m->labels[i][0] == 9) {
            column = 3;
        }
    }
    window = m->window;
    box = m->box;
    box->y = m->dy + window->y;
    do {
    }
    while (0);
    box->x = window->x + m->dx;
    box->w = m->width;
    box->h = m->height;
    half = m->top >> 1;
    for (i = 0; i < m->width; i++) {
        line[i] = '-';
        blank[i] = ' ';
    }
    line[i] = 0;
    blank[i] = 0;
    if ((m->flags & 3) == 1) {
        u32 length = strlen(m->title) + 2;
        dbgWindowPrint(m->box, ((m->width - length) >> 1) + 1, half, m->title, 7);
        dbgWindowPrint(m->box, 0, m->top, line, 7);
    } else {
        strlen(m->labels[0]);
    }
    indent = (m->flags & 3) != 2;
    for (i = 0; i < m->count; i++) {
        if (m->labels[i][0] == 1) {
            dbgWindowPrint(m->box, 0, m->top + i, line, 7);
        } else
            if (m->items[i] & 2) {
            do {
            }
            while (0);
            dbgWindowPrint(m->box, column, (m->top + indent) + i, m->labels[i] + (column != 1), 1);
            if (m->items[i] & 0x10) {
                dbgWindowPrint(m->box, m->width - 2, (m->top + indent) + i, D_00401968, 1);
            }
        } else {
            if (m->items[i] & 1) {
                dbgWindowPrint(m->box, 0, (m->top + indent) + i, blank, 0xC);
            }
            dbgWindowPrint(m->box, column, (m->top + indent) + i, m->labels[i] + (column != 1), 7, box);
            if (m->items[i] & 0x10) {
                dbgWindowPrint(m->box, m->width - 2, (m->top + indent) + i, D_00401968, 7);
            }
            if (m->items[i] & 4) {
                dbgWindowPrint(m->box, 1, (m->top + indent) + i, D_00401970, 7);
            }
            if (m->items[i] & 0xC0) {
                char *mark = D_00401978;
                do {
                    if (!(m->items[i] & 0x40)) {
                        mark = D_00401980;
                    }
                }
                while (0);
                dbgWindowPrint(m->box, m->width - 4, (m->top + indent) + i, mark, 7);
            }
        }
    }
}
