#include "common.h"

typedef struct {
    u8 pad0[2];
    u16 unk2;
    u16 len;
    u8 tag0;
    u8 tag1;
    s32 unk8;
} TtyHdr;
typedef struct {
    volatile s32 socket;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    TtyHdr *wbuf;
    void *rbuf;
    void *q;
} TtyState;
extern TtyState D_01149A90;
extern u8 D_01149AC0[];
extern u8 D_01149C00[];
void FlushCache(s32);
s32 func_002A9C50(s32, void *, void (*)(s32, s32, void *));
void func_002A5C28(s32, s32, void *);
void *func_002A5B80(s32);
s32 func_002A5FE0(void) {
    TtyHdr *h;

    FlushCache(0);
    D_01149A90.socket = func_002A9C50(0x210, &D_01149A90, func_002A5C28);
    if (D_01149A90.socket < 0) {
        return 0;
    }
    D_01149A90.unkC = 0;
    D_01149A90.unk4 = 0;
    D_01149A90.unk8 = 0;
    D_01149A90.rbuf = (void *)((u32)D_01149C00 | 0x20000000);
    h = (TtyHdr *)((u32)D_01149AC0 | 0x20000000);
    D_01149A90.wbuf = h;
    h->unk2 = 0;
    h->len = 0x210;
    h->tag0 = 'E';
    h->tag1 = 'H';
    h->unk8 = 0;
    D_01149A90.q = func_002A5B80(0x100);
    return 1;
}
