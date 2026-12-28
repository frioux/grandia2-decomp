#include "movie.h"

extern void WaitSema(s32);
extern void SignalSema(s32);
extern void scTag2(void *, u32, s32, s32);
extern void setD4Chcr(s32);

s32 viBufReset(ViBuf *r) {
    s32 i;

    r->isActive = 1;
    r->dmaStart = 0;
    r->dmaN = 0;
    r->readBytes = 0;
    r->totalBytes = 0;
    r->env[0] = 0;
    r->env[1] = 0;
    r->env[2] = 0;
    r->env[3] = 0;
    for (i = 0; i < r->n; i++) {
        scTag2(&r->tag[i], (u32)(r->data + i * 2048), 3, 0x80);
    }
    scTag2(&r->tag[i], (u32)r->tag & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = (u32)r->data & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = (u32)r->tag & 0xFFFFFFF;
    *(volatile u32 *)0x1000F590 = 0x10000;
    setD4Chcr(5);
    *(volatile u32 *)0x1000F590 = 0;
    __asm__ volatile("sync");
    return 1;
}

void viBufBeginPut(ViBuf *v, u8 **ptr1, s32 *len1, u8 **ptr2, s32 *len2) {
    s32 off;
    s32 avail;
    s32 room;
    s32 r;
    s32 t;
    s32 b;
    s32 s;
    s32 b2;

    WaitSema(v->sema);
    r = v->dmaN;
    t = r + 2;
    avail = ((v->n - t) << 11) - v->readBytes;
    off = (((v->dmaStart + r) << 11) + v->readBytes) % v->buffSize;
    room = v->buffSize - off;
    if (room >= avail) {
        b2 = (s32)v->data;
        *len1 = avail;
        *len2 = 0;
        *ptr1 = (u8 *)(b2 + off);
        *ptr2 = 0;
    } else {
        *len1 = room;
        b = (s32)v->data;
        s = v->buffSize;
        *ptr1 = (u8 *)(b + off);
        *ptr2 = (u8 *)b;
        *len2 = avail - (s - off);
    }
    SignalSema(v->sema);
}
