#include "common.h"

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
void WaitSema(s32);
void SignalSema(s32);
void func_00278DA8(ViBuf *arg0, u8 **ptr1, s32 *len1, u8 **ptr2, s32 *len2) {
    s32 off;
    s32 avail;
    s32 room;
    s32 r;
    s32 t;
    s32 b;
    s32 s;
    s32 b2;

    WaitSema(arg0->sema);
    r = arg0->dmaN;
    t = r + 2;
    avail = ((arg0->n - t) << 11) - arg0->readBytes;
    off = (((arg0->dmaStart + r) << 11) + arg0->readBytes) % arg0->buffSize;
    room = arg0->buffSize - off;
    if (room >= avail) {
        b2 = (s32)arg0->data;
        *len1 = avail;
        *len2 = 0;
        *ptr1 = (u8 *)(b2 + off);
        *ptr2 = ((void *)0);
    } else {
        *len1 = room;
        b = (s32)arg0->data;
        s = arg0->buffSize;
        *ptr1 = (u8 *)(b + off);
        *ptr2 = (u8 *)b;
        *len2 = avail - (s - off);
    }
    SignalSema(arg0->sema);
}
