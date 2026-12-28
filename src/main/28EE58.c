/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* volatile in delay slots */
#include "common.h"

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

extern volatile s128 _sceIpuInitIqMatrix[];
extern s128 _sceIpuInitVqClut[];

#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define IPU_IN_FIFO (*(volatile s128 *)0x10007010)

static inline void setToChcr(u32 chcr) {
    DIntr();
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B400) = chcr;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    EIntr();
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
