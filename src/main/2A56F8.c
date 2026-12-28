/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _ReleaseAlarm(s32);

void ReleaseAlarm(s32 id) {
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
    _ReleaseAlarm(id);
    __asm__ volatile("sync");
    if (enabled) {
        __asm__ volatile("ei");
    }
}
