#include "common.h"

typedef struct Block {
    struct Block *next;
    struct Block *prev;
    s32 addr;
    s32 size;
    s32 frames;
} Block;
extern Block **gsMemList;
extern Block *gsMemSpareList;
extern s32 gsMemFreeUnits;
extern s32 printf(const char *, ...);
extern char D_003FE268[];
extern char D_003FE280[];
extern char D_003FE298[];
extern char D_003FE2B0[];

void gsMemDump(void) {
    Block *b;
    Block *n;
    b = *gsMemList;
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
