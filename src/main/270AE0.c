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

/* Marks the block at this address to be freed when two more frames have passed. */
void gsMemFree(s32 addr) {
    Block *b = gsMemList->next;

    while (b->addr != addr) {
        if (b->next == 0) {
            return;
        }
        b = b->next;
    }
    if (!(b->size & 0x20000000)) {
        b->frames = 2;
        b->size |= 0x40000000;
    }
}

/* Once a frame: frees the blocks whose frames have run out, joining each with
 * its free neighbours. */
void gsMemUpdate(void) {
    s32 available = gsMemFreeUnits;
    Block *b = gsMemList->next;
    Block *spare = gsMemSpareList;
    Block *next;
    Block *prev;
    Block *near;
    Block *head;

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
    Block *b = gsMemList->next;
    Block *next;
    Block *prev;
    Block *near;
    Block *head;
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
