/* sceMpeg's callbacks, and the DMA channel set-up. */
#include "common.h"

#define REG(a) (*(volatile u32 *)(a))
#define D_ENABLER REG(0x1000F520)
#define D_ENABLEW REG(0x1000F590)
#define D3_CHCR REG(0x1000B000)
#define D4_CHCR REG(0x1000B400)
#define D_SUSPEND 0x10000

typedef struct {
    s64 a;
    s64 b;
} __attribute__((aligned(8))) P;

typedef struct {
    s64 pad0;
    s64 a;
    s64 b;
} __attribute__((aligned(8))) D;

typedef struct {
    u32 base;
    u32 start;
    u32 count;
} S;

extern void switchThread();
extern void viBufAddDMA(s32 *);
extern u8 movVideoDecViBuf[];
extern void viBufStopDMA(s32 *);
extern void viBufRestartDMA(s32 *);
extern void iopUpdate();
extern void viBufGetTs(u8 *, P *);
extern void *memcpy(void *, const void *, unsigned int);
extern void proceedAudio();

s32 videoDecProceedAudio(void);

s32 mpegError(void) {
    return 0x1;
}

s32 mpegNodata(void) {
    videoDecProceedAudio();
    switchThread();
    viBufAddDMA(movVideoDecViBuf);
    return 1;
}

s32 mpegStopDMA(void) {
    viBufStopDMA(movVideoDecViBuf);
    return 1;
}

s32 mpegRestartDMA(void) {
    viBufRestartDMA(movVideoDecViBuf);
    return 1;
}

s32 mpegBackground(void) {
    s32 var_v0;

    iopUpdate();
    var_v0 = 0x18F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
    return 1;
}

s32 mpegTS(s32 unused, D *d) {
    P p[2];

    viBufGetTs(movVideoDecViBuf, p);
    d->a = p[0].a;
    d->b = p[0].b;
    return 1;
}

s32 videoDecCopy2area(u8 *d0, s32 n0, u8 *d1, s32 n1, u8 *s0, s32 m0, u8 *s1, s32 m1) {
    if (n0 + n1 < m0 + m1) {
        return 0;
    } else {
        if (m0 >= n0) {
            memcpy(d0, s0, n0);
            memcpy(d1, s0 + n0, m0 - n0);
            memcpy(d1 + m0 - n0, s1, m1);
        } else if (m1 >= n0 - m0) {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, n0 - m0);
            memcpy(d1, s1 + n0 - m0, m1 - (n0 - m0));
        } else {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, m1);
        }
        return m0 + m1;
    }
    return 0;
}

s32 videoDecProceedAudio(void) {
    proceedAudio();
    return 0;
}

s32 getFifoIndex(S *s, u32 addr) {
    if (addr == ((s->count * 16 + s->start + 0x10) & 0x0FFFFFFF)) {
        return 0;
    }
    return (addr - s->base) >> 11;
}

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

void scTag2(s64 *arg0, s64 arg1, s64 arg2, s64 arg3) {
    *arg0 = (arg1 << 0x20) | ((u64) (arg2 << 0x20) >> 4) | ((u64) (arg3 << 0x20) >> 0x20);
}
