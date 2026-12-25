#include "common.h"

typedef struct Block {
    struct Block *next;
    struct Block *prev;
    s32 addr;
    s32 size;
    s32 frames;
} Block;
extern Block **D_00BBB30C;
extern Block *D_00BBB308;
extern s32 D_00BBB318;
extern Block *func_002707E8(void);

s32 func_00270948(s32 size) {
    Block *b = *D_00BBB30C;
    Block *n;
    s32 count = ((size >> 2) + 0x3F) >> 6;

    while (1) {
        if (b->size == count) {
            D_00BBB318 -= count;
            b->size = count | 0x80000000;
            return b->addr;
        }
        if (b->next == 0) {
            break;
        }
        b = b->next;
    }
    b = *D_00BBB30C;
    while (b->size <= count) {
        if (b->next == 0) {
            return -3;
        }
        b = b->next;
    }
    n = func_002707E8();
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
    D_00BBB318 -= count;
    return n->addr;
}
