#include "common.h"

struct MovTimeStamp;
struct ViBuf;
void func_00278AC0(s64 *, u32, s32, s32);
void func_00278A68(s32);
s32 func_00278AE8(struct ViBuf *, u32, u32, s32, struct MovTimeStamp *, s32);

typedef struct MovTimeStamp {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovTimeStamp;

typedef struct MovDmaTag {
    u64 tag;
    u64 pad;
} MovDmaTag;

typedef struct ViBuf {
    u8 *data;
    MovDmaTag *tag;
    s32 n;
    s32 dmaStart;
    s32 dmaN;
    s32 readBytes;
    s32 buffSize;
    u32 env[9];
    s32 sema;
    s32 isActive;
    s64 totalBytes;
    MovTimeStamp *ts;
    s32 nTs;
    s32 countTs;
    s32 wtTs;
} ViBuf;

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;
s32 CreateSema(SemaParam *);
s32 func_00278AE8(ViBuf *p, u32 base, u32 tags, s32 n, MovTimeStamp *items, s32 nitems) {
    SemaParam sema;
    s32 i;
    MovTimeStamp *it;
    u32 b;
    u32 t;
    u32 mask;
    volatile u32 *enw;

    p->tag = (void *)((tags & 0x0FFFFFFF) | 0x20000000);
    p->data = (void *)base;
    p->n = n;
    p->buffSize = n << 11;
    p->isActive = 1;
    i = 0;
    p->dmaStart = 0;
    p->dmaN = 0;
    p->readBytes = 0;
    p->totalBytes = 0;

    do {
        do {
            do {
                p->ts = items;
            } while (0);
        } while (0);
    } while (0);
    p->nTs = nitems;
    p->countTs = 0;
    p->wtTs = 0;
    do {
        do {
            do {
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
            } while (0);
        } while (0);
    } while (0);
    sema.initCount = 1;
    sema.maxCount = 1;
    p->sema = CreateSema(&sema);
    for (i = 0; i < p->n; i++) {
        func_00278AC0(tags + i * 0x10, base + i * 0x800, 3, 0x80);
    }
    mask = 0x0FFFFFFF;
    enw = (volatile u32 *)0x1000F590;
    func_00278AC0(tags + i * 0x10, tags & mask, 2, 0);
    b = (u32)p->data;
    t = (u32)p->tag;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = b & mask;
    *(volatile u32 *)0x1000B430 = t & mask;
    *enw = 0x10000;
    func_00278A68(5);
    *enw = 0;
    __asm__ volatile("sync");
    return 1;
}
