#include "common.h"

struct MovTimeStamp;
struct ViBuf;
u32 func_002789D0(struct ViBuf *, u32);
void func_00278AC0(s64 *, u32, s32, s32);
void func_00278A68(s32);
s32 func_00278EE0(struct ViBuf *);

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
s32 WaitSema(s32);
void SignalSema(s32);
s32 func_00278EE0(ViBuf *arg0) {
    s32 kick;
    s32 n;
    s32 i;
    s32 j;
    s32 mode;
    s32 idx;
    s32 done;
    s32 tail;
    s32 last;
    u32 madr;
    s32 cnt;
    s32 pos;
    s32 bytes;

    kick = 0;
    WaitSema(arg0->sema);
    if (arg0->isActive == 0) {
        return 0;
    }
    (*(volatile u32 *)(0x1000F590)) = 0x10000;
    func_00278A68(5);
    (*(volatile u32 *)(0x1000F590)) = 0;
    __asm__ volatile("sync");
    madr = (*(volatile u32 *)(0x1000B400));
    pos = func_002789D0(arg0, (*(volatile u32 *)(0x1000B410)));
    cnt = arg0->n;
    done = (pos + cnt - arg0->dmaStart) % cnt;
    arg0->dmaStart = (arg0->dmaStart + done) % cnt;
    arg0->dmaN -= done;
    tail = arg0->dmaStart + arg0->dmaN;
    idx = tail % cnt;
    bytes = arg0->readBytes;
    n = bytes / 2048;
    arg0->readBytes = bytes - n * 2048;
    if (n > 0) {
        last = (tail - 1 + cnt) % cnt;
        func_00278AC0(&arg0->tag[last], arg0->data + last * 2048, 3, 0x80);
        kick = 1;
    }
    j = idx;
    for (i = 0; i < n; i++) {
        mode = (i == n - 1) ? 0 : 3;
        func_00278AC0(&arg0->tag[j], arg0->data + j * 2048, mode, 0x80);
        j = (j + 1) % arg0->n;
    }
    arg0->dmaN += n;
    if (arg0->dmaN != 0) {
        if (kick) {
            madr = (madr & 0x0FFFFFFF) | 0x30000000;
        }
        func_00278A68(madr | 0x100);
    }
    SignalSema(arg0->sema);
    return 1;
}
