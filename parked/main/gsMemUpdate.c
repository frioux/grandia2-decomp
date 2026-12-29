/* score 285: ours keeps a copy of the block before. */
#include "common.h"

/* A block of GS memory; the top bits of its size say what it waits for. */
typedef struct Block {
    struct Block *next;
    struct Block *prev;
    s32 addr;
    s32 size;
    s32 frames;
} Block;
extern Block *gsMemSpareList;
extern Block *gsMemList;
extern s32 gsMemFreeUnits;

void gsMemUpdate(void) {
s32 available = gsMemFreeUnits; Block *b = gsMemList->next; Block *spare = gsMemSpareList;
Block *next; Block *prev; Block *n; s32 size;
do {
 if (b->size & 0x40000000) { if (b->frames != 0) { b->frames--; next = b->next; } else {
available += (b->size &= 0x1FFFFFFF);
n = b->prev; if (n != 0 && n->size > 0) { prev = n;
join:
prev->next = b->next; prev->size += b->size;
n = b->next; if (n != 0) { n->prev = b->prev; }
b->prev = spare; b->next = spare->next; spare->next = b;
if (b->next != 0) { b->next->prev = b; }
b = prev;
}
next = b->next; if (next != 0 && next->size > 0) { b = next; prev = b->prev; goto join; }
}
 } else { next = b->next; }
} while ((b = next) != 0);
gsMemFreeUnits = available;
}
