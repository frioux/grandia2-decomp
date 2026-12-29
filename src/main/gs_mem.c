/* The GS memory allocator: blocks of GS memory in a doubly linked list, and a
 * list of the unused list entries. */
#include "gs_mem.h"

extern GsMemBlock gsMemNodes[];
extern GsMemBlock *gsMemSpareList;
extern GsMemBlock *gsMemList;
extern GsMemBlock *gsMemListHead;
extern GsMemBlock *gsMemListTail;
extern s32 gsMemFreeUnits;
extern void printf(char *);

GsMemBlock *gsMemNodeGet(void) {
    GsMemBlock *head = gsMemSpareList;
    GsMemBlock *node = head->next;

    if (node == 0) {
        printf(STR_003FE1F0);
        while (1) {
        }
    }
    node->prev->next = node->next;
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    return node;
}

void gsMemInit(void) {
    GsMemBlock *n;
    s32 i;

    gsMemFreeUnits = 0x1440;
    gsMemList = gsMemNodes;
    gsMemListHead = gsMemListTail = gsMemNodes + 1;
    gsMemSpareList = gsMemNodes + 2;
    for (i = 3; i < 511; i++) {
        gsMemNodes[i].next = &gsMemNodes[i + 1];
        gsMemNodes[i].prev = &gsMemNodes[i - 1];
        gsMemNodes[i].size = 0;
    }
    gsMemNodes[0].next = 0;
    gsMemNodes[2].next = &gsMemNodes[3];
    gsMemNodes[511].prev = &gsMemNodes[510];
    gsMemNodes[2].size = 0;
    gsMemNodes[511].next = 0;
    gsMemNodes[2].prev = 0;
    gsMemNodes[1].next = 0;
    gsMemNodes[1].prev = 0;
    gsMemNodes[0].prev = 0;
    n = gsMemNodeGet();
    n->size = 0x1440;
    n->addr = 0x2BC0;
    n->prev = gsMemList;
    n->next = gsMemList->next;
    gsMemList->next = n;
    if (n->next != 0) {
        n->next->prev = n;
    }
}

s32 gsMemAlloc(s32 size) {
    GsMemBlock *b = gsMemList->next;
    GsMemBlock *n;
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
    b = gsMemList->next;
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

void gsMemFree(s32 key) {
    GsMemBlock *n = gsMemList->next;

    while (n->addr != key) {
        if (n->next == 0) {
            return;
        }
        n = n->next;
    }
    if (!(n->size & 0x20000000)) {
        n->frames = 2;
        n->size |= 0x40000000;
    }
}

/* Once a frame: frees the blocks whose frames have run out, joining each with
 * its free neighbours. */
void gsMemUpdate(void) {
    s32 available = gsMemFreeUnits;
    GsMemBlock *b = gsMemList->next;
    GsMemBlock *spare = gsMemSpareList;
    GsMemBlock *next;
    GsMemBlock *prev;
    GsMemBlock *near;
    GsMemBlock *head;

    do {
        if (b->size & 0x40000000) {
            if (b->frames != 0) {
                b->frames--;
                next = b->next;
            } else {
                available += (b->size &= 0x1FFFFFFF);
                near = b->prev;
                head = spare; /* matching quirk: two names of the list, and prev set twice */
                prev = near;
                if (near != 0 && prev->size > 0) {
                    prev = near;
                join:
                    prev->next = b->next;
                    prev->size += b->size;
                    near = b->next;
                    if (near != 0) {
                        near->prev = b->prev;
                    }
                    b->prev = head;
                    b->next = spare->next;
                    spare->next = b;
                    if (b->next != 0) {
                        b->next->prev = b;
                    }
                    b = prev;
                }
                next = b->next;
                if (next == 0) {
                    break;
                }
                if (next->size > 0) {
                    b = next;
                    prev = b->prev;
                    goto join;
                }
            }
        } else {
            next = b->next;
        }
    } while ((b = next) != 0);
    gsMemFreeUnits = available;
}

/* Frees the block at this address now, and joins it with its free neighbours. */
void gsMemFreeNow(s32 addr) {
    GsMemBlock *b = gsMemList->next;
    GsMemBlock *next;
    GsMemBlock *prev;
    GsMemBlock *near;
    GsMemBlock *head;
    s32 size;
    s32 units;
    s32 free;
    volatile s32 unused; /* matching quirk: room in the frame */

    while (b->addr != addr) {
        if (b->next == 0) {
            return;
        }
        b = b->next;
    }
    size = b->size;
    if (size & 0x20000000) {
        return;
    }
    b->frames = 0;
    units = gsMemFreeUnits;
    free = size & 0x1FFFFFFF;
    units += free;
    b->size = free;
    gsMemFreeUnits = units;
    near = b->prev;
    head = 0; /* matching quirk, as is setting prev twice */
    prev = near;
    if (near != 0 && prev->size > 0) {
        prev = near;
    join:
        prev->next = b->next;
        prev->size += b->size;
        near = b->next;
        if (near != 0) {
            near->prev = b->prev;
        }
        head = gsMemSpareList;
        b->prev = head;
        b->next = head->next;
        head->next = b;
        if (b->next != 0) {
            b->next->prev = b;
        }
        b = prev;
    }
    next = b->next;
    if (next == 0) {
        return;
    }
    if (next->size > 0) {
        b = next;
        prev = b->prev;
        goto join;
    }
}
