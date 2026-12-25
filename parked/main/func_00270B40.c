/* permuter best, score 700 (it may carry permuter constructs). Earlier note:
 score 1295: register allocation; the merge is written with gotos (the disc
*/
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
    Block *new_var2;
    struct Block *new_var;
    Block *b;
    Block *p;
    Block *n;
    b = D_00BBB30C->next;
    new_var2 = b;
    do {
        if (b->size & 0x40000000) {
            if (b->frames != 0) {
                b->frames--;
            } else {
                b->size &= 0x1FFFFFFF;
                D_00BBB318 += b->size;
                p = (new_var = b->prev);
                if ((p == 0) || (p->size <= 0)) {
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
                D_00BBB308->next = new_var2;
                if (new_var2->next != 0) {
                    new_var2->next->prev = new_var2;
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
        }
        b = b->next;
    }
    while (new_var2 != 0);
}
