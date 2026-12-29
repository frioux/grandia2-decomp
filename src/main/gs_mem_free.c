/* The GS memory allocator: freeing everything, marking and listing. */
#include "gs_mem.h"

extern GsMemBlock *gsMemList;
extern void gsMemFree(s32);
extern GsMemBlock *gsMemSpareList;
extern s32 gsMemFreeUnits;
extern s32 printf(const char *, ...);
extern char D_003FE268[];
extern char D_003FE280[];
extern char D_003FE298[];
extern char D_003FE2B0[];

void gsMemMarkPermanent(void) {
    s32 mask;
    s32 busy;
    GsMemBlock *b;
    u32 old;

    b = gsMemList->next;
    mask = 0x80000000;
    do {
        u32 flags = b->size;
        busy = flags & mask;
        do {
        } while (0); /* needed to match */
        if (busy) {
            old = flags;
            b->size = old;
            b->size = b->size | 0x20000000;
        }
        b = b->next;
    } while (b != 0);
}

void gsMemFreeAll(void) {
    void *temp_v0;
    void *var_s0;

    var_s0 = gsMemList->next;
    do {
        if ((*(s32 *)((u8 *)(var_s0) + 0xC)) & 0x80000000) {
            gsMemFree((*(s32 *)((u8 *)(var_s0) + 8)));
        }
        temp_v0 = (*(void **)((u8 *)(var_s0) + 0));
        var_s0 = temp_v0;
    } while (temp_v0 != 0);
}

void gsMemDump(void) {
    GsMemBlock *b;
    GsMemBlock *n;
    b = gsMemList->next;
    do {
        if (b->size > 0) {
            printf(D_003FE268, b->size & 0x1FFFFFFF, b->addr, b->size & 0xE0000000);
        } else if (b->size & 0x40000000) {
            printf(D_003FE280, b->size & 0x1FFFFFFF, b->addr, b->size & 0xE0000000);
        } else {
            printf(D_003FE298, b->size & 0x1FFFFFFF, b->addr, b->size & 0xE0000000);
        }
        /* does nothing, but without it the next block is held in another register */
        b->size++;
        b->size--;
        n = b->next;
        b = n;
    }
    while (n != 0);
    printf(D_003FE2B0);
}
