/* score 340: the disc reads the size of the block before again at the merge; ours keeps it in a register. */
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

void gsMemUpdate(void) {
    s32 available = gsMemFreeUnits;
    Block *b = *gsMemList;
    Block *spare = gsMemSpareList;
    Block *next;
    Block *prev;
    Block *after;

    do {
        if (b->size & 0x40000000) {
            if (b->frames != 0) {
                b->frames--;
                next = b->next;
            } else {
                prev = b->prev;
                available += (b->size = b->size & 0x1FFFFFFF);
                if (prev == 0 || prev->size <= 0) {
                    goto check;
                }
            join:
                prev->next = b->next;
                prev->size += b->size;
                after = b->next;
                if (after != 0) {
                    next->prev = b->prev;
                }
                b->prev = spare;
                b->next = spare->next;
                spare->next = b;
                if (b->next != 0) {
                    b->next->prev = b;
                }
                b = prev;
            check:
                next = b->next;
                if (next != 0 && next->size > 0) {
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
