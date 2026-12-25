/* score 915, 31 rows differ: 124 bytes against the disc's 120. */
#include "common.h"
/* G: 8 */

typedef struct {
    s32 unk0;
    s32 *state[2];
    s32 head;
    s32 count;
    s32 size;
} Q;

void func_00279C50(Q *q) {
    u32 stat;

    do {
        __asm__ volatile("di\n\tsync.p\n\tmfc0 %0, $12" : "=r"(stat));
    } while (stat & 0x10000);
    *q->state[q->head] = 2;
    q->count++;
    q->head = (q->head + 1) % q->size;
    __asm__ volatile("ei");
}

