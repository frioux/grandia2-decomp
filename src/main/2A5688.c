/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _SetAlarm(u16, void (*)(void), void *);

void SetAlarm(u16 time, void (*handler)(void), void *arg) {
    u32 enabled, status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    _SetAlarm(time, handler, arg);
    __asm__ volatile("sync");
    if (enabled) {
        __asm__ volatile("ei");
    }
}
