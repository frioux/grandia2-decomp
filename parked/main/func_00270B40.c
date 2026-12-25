/* score 1295: register allocation; the merge is written with gotos (the disc
   keeps one copy of it) and our compiler shares p->size with the test */
#include "common.h"

typedef struct Block {
    struct Block *next;
    struct Block *prev;
    s32 addr;
    s32 size;
    s32 frames;
} Block;
extern Block *D_00BBB308;
extern Block *D_00BBB30C;
extern s32 D_00BBB318;


void func_00270B40(void) {
    Block *b;
    Block *p;
    Block *n;

    b = D_00BBB30C->next;
    do {
        if (b->size & 0x40000000) {
            if (b->frames != 0) {
                b->frames--;
            } else {
                b->size &= 0x1FFFFFFF;
                D_00BBB318 += b->size;
    p = b->prev;
                if (p == 0 || p->size <= 0) {
                    goto next;
                }
join:
                p->next = b->next;
                p->size += b->size;
                if (b->next != 0) {
                    b->next->prev = b->prev;
                }
                b->prev = D_00BBB308;
                b->next = D_00BBB308->next;
                D_00BBB308->next = b;
                if (b->next != 0) {
                    b->next->prev = b;
                }
                b = p;
next:
                n = b->next;
                if (n != 0 && n->size > 0) {
                    b = n;
                    p = b->prev;
                    goto join;
                }
            }
        }
        b = b->next;
    } while (b != 0);
}
