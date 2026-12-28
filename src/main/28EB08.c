/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* volatile in delay slots */
#include "common.h"

static inline void DIntr(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

static inline void EIntr(void) {
    __asm__ volatile("ei");
}

#define REG(a) (*(volatile u32 *)(a))

typedef struct {
    u32 d4madr;
    u32 d4tadr;
    u32 d4qwc;
    u32 d4chcr;
    u32 d3madr;
    u32 d3qwc;
    u32 d3chcr;
    u32 ipubp;
    u32 ipuctrl;
} sceIpuDmaEnv;

static inline void setFromChcr(u32 chcr) {
    DIntr();
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B000) = chcr;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    EIntr();
}

static inline void setToChcr(u32 chcr) {
    DIntr();
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B400) = chcr;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    EIntr();
}

void sceIpuStopDMA(sceIpuDmaEnv *env) {
    setToChcr(1);
    env->d4madr = REG(0x1000B410);
    env->d4tadr = REG(0x1000B430);
    env->d4qwc = REG(0x1000B420);
    env->d4chcr = REG(0x1000B400);
    while (REG(0x10002010) & 0xF0) {
    }
    setFromChcr(0);
    env->d3madr = REG(0x1000B010);
    env->d3qwc = REG(0x1000B020);
    env->d3chcr = REG(0x1000B000);
    env->ipubp = REG(0x10002020);
    env->ipuctrl = REG(0x10002010);
}

void sceIpuRestartDMA(sceIpuDmaEnv *env) {
    u32 bp;
    u32 n;
    u32 qwc;
    u32 madr;

    bp = env->ipubp & 0x7F;
    n = ((env->ipubp >> 16) & 3) + ((env->ipubp >> 8) & 0xF);
    madr = env->d4madr - n * 16;
    qwc = env->d4qwc + n;
    if (env->d3madr != 0 && env->d3qwc != 0) {
        REG(0x1000B010) = env->d3madr;
        REG(0x1000B020) = env->d3qwc;
        setFromChcr(env->d3chcr | 0x100);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    REG(0x10002000) = bp;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    if (madr != 0 && qwc != 0) {
        REG(0x1000B410) = madr;
        REG(0x1000B430) = env->d4tadr;
        REG(0x1000B420) = qwc;
        setToChcr(env->d4chcr | 0x100);
    }
}
