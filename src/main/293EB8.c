#include "common.h"

typedef struct Menu {
    char *title;
    char **labels;
    s32 *flags;
    s32 count;
    s32 unk10[7];
    s32 type;
} Menu;
extern u32 strlen(const char *);

void dbgMenuMeasure(u32 *w, u32 *h, u32 *top, Menu *m) {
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
        if (m->flags[i] & 0xC0) {
            length += 4;
        } else if (m->flags[i] & 0x10) {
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
