#include "common.h"

extern void func_00278020();

s32 videoDecProceedAudio(void) {
    func_00278020();
    return 0;
}

typedef struct {
    u32 base;
    u32 start;
    u32 count;
} S;

s32 getFifoIndex(S *s, u32 addr) {
    if (addr == ((s->count * 16 + s->start + 0x10) & 0x0FFFFFFF)) {
        return 0;
    }
    return (addr - s->base) >> 11;
}

#define REG(a) (*(volatile u32 *)(a))
#define D_ENABLER REG(0x1000F520)
#define D_ENABLEW REG(0x1000F590)
#define D3_CHCR REG(0x1000B000)
#define D4_CHCR REG(0x1000B400)
/* suspends every DMA channel while a channel's control register is written */
#define D_SUSPEND 0x10000

void setD3Chcr(u32 chcr) {
    D_ENABLEW = D_ENABLER | D_SUSPEND;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_SUSPEND;
    if (!(chcr & 0x100)) {
        __asm__ volatile("sync");
    }
}

void setD4Chcr(u32 chcr) {
    D_ENABLEW = D_ENABLER | D_SUSPEND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_SUSPEND;
    if (!(chcr & 0x100)) {
        __asm__ volatile("sync");
    }
}
