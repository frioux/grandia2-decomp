/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */

typedef unsigned int u128 __attribute__((mode(TI)));

extern u128 sceGsResetPackets[];

void sceGsResetPath(void) {
    register u32 t __asm__("$4");

    *(volatile u32 *)0x10003C10 = 1;
    *(volatile u32 *)0x10003C20 = 2;
    t = 0;
    __asm__ volatile("sync");
    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(t) : "0"(t));
    t |= 0x200;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(t));
    __asm__ volatile("sync.p");
    *(volatile u128 *)0x10005000 = sceGsResetPackets[0];
    *(volatile u128 *)0x10005000 = sceGsResetPackets[1];
    *(volatile u32 *)0x10003000 = 1;
}
