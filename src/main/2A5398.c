/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _InvalidDCache(u32, u32);
void iInvalidDCache(u32 arg0, u32 arg1) {
    _InvalidDCache(arg0 & 0xFFFFFFC0, arg1 & 0xFFFFFFC0);
}

/* Invalidate or write back the data cache lines holding start to end, going
 * through both ways of every index. */
void _SyncDCache(u32 start, u32 end) {
    s32 i;
    u32 tag;
    u32 address;

    for (i = 0; i < 0x1000; i += 0x40) {
        __asm__ volatile("sync");
        __asm__ volatile("cache 0x10, 0x0(%0)" : : "r"(i));
        __asm__ volatile("sync");
        __asm__ volatile("mfc0 %0, $28" : "=r"(tag));
        address = (tag & 0xFFFFF000) + i;
        if (!(address < start || end < address)) {
            __asm__ volatile("sync");
            __asm__ volatile("cache 0x16, 0x0(%0)" : : "r"(i));
            __asm__ volatile("sync");
        }
        __asm__ volatile("sync");
        __asm__ volatile("cache 0x10, 0x1(%0)" : : "r"(i));
        __asm__ volatile("sync");
        __asm__ volatile("mfc0 %0, $28" : "=r"(tag));
        address = (tag & 0xFFFFF000) + i;
        if (!(address < start || end < address)) {
            __asm__ volatile("sync");
            __asm__ volatile("cache 0x16, 0x1(%0)" : : "r"(i));
            __asm__ volatile("sync");
        }
        __asm__ volatile("sync");
    }
}
