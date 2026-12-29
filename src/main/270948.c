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
extern Block *gsMemNodeGet(void);

s32 gsMemAlloc(s32 size) {
    Block *b = *gsMemList;
    Block *n;
    s32 count = ((size >> 2) + 0x3F) >> 6;

    while (1) {
        if (b->size == count) {
            gsMemFreeUnits -= count;
            b->size = count | 0x80000000;
            return b->addr;
        }
        if (b->next == 0) {
            break;
        }
        b = b->next;
    }
    b = *gsMemList;
    while (b->size <= count) {
        if (b->next == 0) {
            return -3;
        }
        b = b->next;
    }
    n = gsMemNodeGet();
    n->next = b;
    n->size = count | 0x80000000;
    n->prev = b->prev;
    b->size -= count;
    n->addr = b->addr;
    b->prev = n;
    b->addr += count;
    if (n->prev != 0) {
        n->prev->next = n;
    }
    gsMemFreeUnits -= count;
    return n->addr;
}

/* allocates GS memory for a w by h texture in pixel format psm */
s32 gsMemAllocTexture(s32 w, s32 h, u32 psm) {
    s32 size;

    if (w == h && h <= 0x40) {
        size = h * h;
    } else {
        size = (((w + 0x3F) >> 6) << 6) * (((h + 0x3F) >> 6) << 6);
    }
    switch (psm) {
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        break;
    case 20:
        size >>= 1;
        break;
    case 2:
        size <<= 1;
        break;
    case 0:
    case 1:
        size <<= 2;
        break;
    }
    return gsMemAlloc(size);
}
