/* score 256, 10 rows differ: 332 bytes against the disc's 340. */
#include "common.h"

typedef struct M {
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
    s32 sub0;
} unused;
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
extern void func_00293EB8();
extern s32 func_00290550(s32, s32, s32, s32, s32, s32);

void func_00294100(s32 window, s32 x, s32 y, s32 w, s32 z, S *m, s32 mode) {
    s32 size[3];
    s32 i;
    size[0] = w;
    size[1] = z;
    size[2] = z;
    m->mode = mode;
    func_00293EB8(&size[0], &size[1], &size[2], m, z);
    {
        s32 a = size[1];
        m->box = func_00290550(x, y, size[0], a, 4, 0);
    }
    m->x = x;
    m->y = y;
    m->w = size[0];
    m->h = size[1];
    m->z = size[2];
    m->window = window;
    m->id = 0;
    for (i = 0; i < m->count; i++) {
        if (m->items[i] & 0x10) {
            func_00294100(m->box, size[0] - 1, (size[2] + i) + (size[2] != 0), 0, 0, m->sub[i], 2);
            m->sub[i]->id = ((m->id & 0xF) + (i << 8)) + 1;
        }
    }
}
