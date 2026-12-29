#include "common.h"

extern volatile s32 gsVblankCount;
s32 vblankCount(void) {
    return gsVblankCount;
}

extern s32 vifSendingIndex;
extern s32 vifLastSentIndex;
extern s32 vifDmaTimerCount;
extern s32 vifBufferState[];

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

s32 vifDmaHandler(void) {
    s32 slot;

    disable();
    slot = vifSendingIndex;
    if (slot != -1) {
        vifDmaTimerCount = *(volatile s32 *)0x10000800;
        vifBufferState[slot] = 4;
        vifLastSentIndex = slot;
        vifSendingIndex = -1;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
