#include "common.h"
/* G: 8 */

s32 func_00279C38(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x10) == *(s32 *)((u8 *)(arg0) + 0x14);
}

typedef struct {
    s32 unk0;
    s32 *state[2];
    volatile s32 head;
    volatile s32 count;
    s32 size;
} Q;

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void func_00279C50(Q *q) {
    disable();
    *q->state[q->head] = 2;
    q->count++;
    q->head = (q->head + 1) % q->size;
    __asm__ volatile("ei");
}
