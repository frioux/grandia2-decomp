/* permuter best, score 60 (it may carry permuter constructs). */
#include "common.h"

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

void gsMemFreeNow(s32 addr) {
    Block *b;
    Block *p;
    Block *n;
    volatile unsigned int pad;
    struct Block *new_var2;
    struct Block *new_var;
    b = gsMemList->next;
    while (b->addr != addr) {
        new_var = b->next;
        if (new_var == 0) {
            return;
        }
        b = b->next;
    }
    if (b->size & 0x20000000) {
        return;
    }
//{
    b->size &= 0x1FFFFFFF;
    b->frames = 0;
//|
    b->frames = 0;
    b->size &= 0x1FFFFFFF;
//|
    {
        s32 size = b->size & 0x1FFFFFFF;

        b->frames = 0;
        b->size = size;
    }
//|
    {
        s32 size = b->size;

        b->frames = 0;
        b->size = size & 0x1FFFFFFF;
    }
//}
    gsMemFreeUnits += b->size;
    p = (new_var2 = b->prev);
    if ((p == 0) || (p->size <= 0)) {
        goto next;
    }
    join:
    p->next = b->next;
    p->size += b->size;
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    b->prev = gsMemSpareList;
    b->next = gsMemSpareList->next;
    gsMemSpareList->next = b;
    new_var = b->next;
    if (new_var != 0) {
        new_var->prev = b;
    }
    b = p;
    next:
    n = b->next;
    if ((n != 0) && (n->size > 0)) {
        b = n;
        p = b->prev;
        goto join;
    }
}
