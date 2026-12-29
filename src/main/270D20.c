#include "common.h"

typedef struct B {
    struct B *next;
    s32 unk4;
    s32 unk8;
    u32 flags;
} B;
extern B **gsMemList;

void gsMemMarkPermanent(void) {
    s32 mask;
    s32 busy;
    B *b;
    u32 old;

    b = *gsMemList;
    mask = 0x80000000;
    do {
        u32 flags = b->flags;
        busy = flags & mask;
        do {
        } while (0); /* needed to match */
        if (busy) {
            old = flags;
            b->flags = old;
            b->flags = b->flags | 0x20000000;
        }
        b = b->next;
    } while (b != 0);
}
