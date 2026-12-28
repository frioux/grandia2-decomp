/* score 90: same size as the disc; the counter and the data pointer of the
 * second loop sit in each other's registers. */

#include "movie.h"

extern s32 CreateSema(SemaParam *);
extern void scTag2(void *, u32, s32, s32);
extern void setD4Chcr(s32);

s32 viBufCreate(ViBuf *p, u32 base, u32 tags, s32 n, MovTimeStamp *items, s32 nitems) {
    SemaParam sema;
    s32 i;
    MovTimeStamp *it;

    p->tag = (MovDmaTag *)((tags & 0x0FFFFFFF) | 0x20000000);
    p->data = (u8 *)base;
    p->n = n;
    p->buffSize = n << 11;
    p->isActive = 1;
    p->dmaStart = 0;
    p->dmaN = 0;
    p->readBytes = 0;
    p->totalBytes = 0;
    p->ts = items;
    p->nTs = nitems;
    p->countTs = 0;
    p->wtTs = 0;
    i = 0;
    if (nitems > 0) {
    loop:
        it = &items[i];
        i++;
        it->pts = -1;
        it->pos = 0;
        it->dts = -1;
        it->len = 0;
        if (i < nitems) {
            goto loop;
        }
    }
    sema.initCount = 1;
    sema.maxCount = 1;
    p->sema = CreateSema(&sema);
    for (i = 0; i < p->n; i++) {
        scTag2((void *)(tags + i * 0x10), base + i * 0x800, 3, 0x80);
    }
    scTag2((void *)(tags + i * 0x10), tags & 0x0FFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = (u32)p->data & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B430 = (u32)p->tag & 0x0FFFFFFF;
    *(volatile u32 *)0x1000F590 = 0x10000;
    setD4Chcr(5);
    *(volatile u32 *)0x1000F590 = 0;
    __asm__ volatile("sync");
    return 1;
}
