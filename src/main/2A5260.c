/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A5260(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 0)) = 0x200000;
    *((s32 *) (((u8 *) arg0) + 4)) = 0;
    *((s32 *) (((u8 *) arg0) + 8)) = 0;
}

/* Invalidate or write back the data cache lines holding start to end, going
 * through both ways of every index. */
void _InvalidDCache(u32 start, u32 end) {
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
            __asm__ volatile("cache 0x14, 0x0(%0)" : : "r"(i));
            __asm__ volatile("sync");
        }
        __asm__ volatile("sync");
        __asm__ volatile("cache 0x10, 0x1(%0)" : : "r"(i));
        __asm__ volatile("sync");
        __asm__ volatile("mfc0 %0, $28" : "=r"(tag));
        address = (tag & 0xFFFFF000) + i;
        if (!(address < start || end < address)) {
            __asm__ volatile("sync");
            __asm__ volatile("cache 0x14, 0x1(%0)" : : "r"(i));
            __asm__ volatile("sync");
        }
        __asm__ volatile("sync");
    }
}
