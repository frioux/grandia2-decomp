#include "common.h"

extern volatile s32 D_0040FF60;
s32 vblankCount(void) {
    return D_0040FF60;
}

extern s32 D_00820B9C;
extern s32 D_00420B08;
extern s32 D_002E70C4;
extern s32 D_420B10[];

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

s32 func_00260340(void) {
    s32 slot;

    disable();
    slot = D_00820B9C;
    if (slot != -1) {
        D_002E70C4 = *(volatile s32 *)0x10000800;
        D_420B10[slot] = 4;
        D_00420B08 = slot;
        D_00820B9C = -1;
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
