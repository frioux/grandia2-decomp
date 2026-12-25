#include "common.h"

#define REG(a) (*(volatile u32 *)(a))

void func_00278A68(u32 chcr) {
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B400) = chcr;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    __asm__ volatile("");
    if (!(chcr & 0x100)) {
        __asm__ volatile("sync");
    }
}
