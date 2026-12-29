#include "common.h"

typedef struct M {
    s32 unk0[2];
    u32 *items;
    s32 count;
    s32 unk10[2];
    s32 x, y;
    s32 unk20[4];
    struct M **sub;
} M;
extern void dbgMenuMeasure(s32 *, s32, s32 *, M *);

void dbgMenuLayout(s32 *x, s32 b, s32 *y, M *m) {
    s32 i;

    dbgMenuMeasure(x, b, y, m);
    for (i = 0; i < m->count; i++) {
        if (m->items[i] & 0x10) {
            M *s = m->sub[i];

            s->x = m->x + *x - 1;
            s->y = m->y + *y + i;
            dbgMenuLayout((s32 *)&s->unk20[0], (s32)&s->unk20[1], (s32 *)&s->unk20[2], s);
        }
    }
}

typedef struct S {
    s32 unk0[2];
    u32 *items;
    s32 count;
    s32 window;
    s32 box;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 z;
    s32 mode;
    struct S **sub;
    s32 unk34;
    u16 id;
} S;
extern void dbgMenuMeasure();
extern s32 dbgWindowOpen(s32, s32, s32, s32, s32, s32);

void dbgMenuAttach(s32 window, s32 x, s32 y, s32 w, s32 top, S *m, s32 mode) {
    s32 h;
    s32 i;

    m->mode = mode;
    h = top;
    dbgMenuMeasure(&w, &h, &top, m);
    m->box = dbgWindowOpen(x, y, w, h, 4, 0);
    m->x = x;
    m->y = y;
    m->w = w;
    m->h = h;
    m->z = top;
    m->window = window;
    m->id = 0;
    for (i = 0; i < m->count; i++) {
        if (m->items[i] & 0x10) {
            dbgMenuAttach(m->box, w - 1, (top + i) + (top != 0), 0, 0, m->sub[i], 2);
            m->sub[i]->id = ((m->id & 0xF) + (i << 8)) + 1;
        }
    }
}
