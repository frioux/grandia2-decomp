/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern u8 *D_003FA72C;

u8 *EndOfHeap(void);
s32 *__errno(void);

void *sbrk(s32 increment) {
    u32 enabled, status;
    u8 *old, *new;

    __asm__ volatile("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    new = D_003FA72C + increment;
    if (EndOfHeap() < new) {
        *__errno() = 12;
        if (enabled) {
            __asm__ volatile("ei");
        }
        return (void *) -1;
    }
    old = D_003FA72C;
    D_003FA72C = new;
    if (enabled) {
        __asm__ volatile("ei");
    }
    return old;
}
