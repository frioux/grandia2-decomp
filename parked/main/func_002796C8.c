#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 offset;
    s32 size;
} E;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 blocks;
    u8 pad[0x44];
    E *items;
    s32 cap;
    s32 count;
    s32 end;
} M;

s32 func_002796C8(M *m, s32 pos) {
    s32 found = 0;
    s32 hit = 0;
    s32 size = m->blocks << 11;
    s32 i;

    for (i = 0; i < m->count; i++) {
        E *e = &m->items[(m->end - m->count + m->cap + i) % m->cap];

        if ((pos + size - e->offset) % size < e->size) {
            found = 1;
            hit = 1;
        }
        if (found) {
            break;
        }
    }
    return hit;
}

