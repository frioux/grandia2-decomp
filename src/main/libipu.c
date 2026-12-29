/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libipu: stopping, restarting and starting the IPU and its DMA channels. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

#define REG(a) (*(volatile u32 *)(a))
#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define IPU_IN_FIFO (*(volatile s128 *)0x10007010)

extern volatile s128 _sceIpuInitIqMatrix[];
extern s128 _sceIpuInitVqClut[];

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

u32 sceIpuSync(s32 arg0, s32 arg1) {
    u32 r = 0;

    switch (arg0) {
    case 0:
        while (*(volatile s32 *)0x10002010 < 0) {
        }
        r = 0;
        break;
    case 1:
        r = *(volatile u32 *)0x10002010 >> 31;
        break;
    }
    return r;
}

void sceIpuInit(void) {
    setToChcr(1);
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = _sceIpuInitIqMatrix[0];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[1];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[2];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[3];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[4];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[4];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[4];
    IPU_IN_FIFO = _sceIpuInitIqMatrix[4];
    IPU_CMD = 0x50000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x58000000;
    while (IPU_CTRL < 0) {
    }
    IPU_IN_FIFO = _sceIpuInitVqClut[0];
    IPU_IN_FIFO = _sceIpuInitVqClut[1];
    IPU_CMD = 0x60000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x90000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
}
