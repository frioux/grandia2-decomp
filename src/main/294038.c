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
