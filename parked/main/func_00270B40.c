/* permuter best, score 350: the allocator tick (merges free neighbours onto the spare list).
   It may carry permuter constructs; check them against the disc before trusting one. */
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
    Block *new_var;
    Block *spare = gsMemSpareList;
    Block *next;
    Block *prev;
    s16 temp_new;
    temp_new = prev->size;
    do {
        s32 size = b->size;
        do {
            if (size & 0x40000000) {
                if (b->frames != 0) {
                    b->frames--;
                    next = b->next;
                } else {
                    prev = b->prev;
                    available += (b->size = size & 0x1FFFFFFF);
                    if ((prev == 0) || (temp_new <= 0)) {
                        goto check;
                    }
                    merge:
                    prev->next = b->next;
                    prev->size += b->size;
                    if (b->next != 0) {
                        b->next->prev = b->prev;
                    }
                    b->prev = spare;
                    new_var = b;
                    new_var->next = spare->next;
                    spare->next = b;
                    if (b->next != 0) {
                        b->next->prev = b;
                    }
                    b = prev;
                    check:
                    next = b->next;
                    if ((next != 0) && (next->size > 0)) {
                        b = next;
                        prev = b->prev;
                        goto merge;
                    }
                }
            } else {
                next = b->next;
            }
        }
        while (0);
        b = next;
    }
    while (b != 0);
    do {
        if (b || prev) {
            gsMemFreeUnits = available;
        } else {
            gsMemFreeUnits = available;
        }
    }
    while (0);
}
