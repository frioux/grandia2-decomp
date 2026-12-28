/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 275: the byte count is kept in another register, which shifts the allocation. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS : 60;
} GifTag;

typedef struct {
    GifTag giftag0;
    u64 bitbltbuf;
    u64 bitbltbufaddr;
    u64 trxpos;
    u64 trxposaddr;
    u64 trxreg;
    u64 trxregaddr;
    u64 trxdir;
    u64 trxdiraddr;
    GifTag giftag1;
} LoadImage;

extern char D_003FF9A0[];
void printf(const char *, ...);

s32 sceGsSetDefLoadImage(LoadImage *lp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h) {
    s32 nqw = 0;

    switch (dpsm) {
    case 0:
    case 0x30:
        nqw = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        nqw = (w * h * 3) >> 4;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        nqw = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        nqw = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        nqw = (w * h) >> 5;
        break;
    }
    if (nqw > 0x7FFF) {
        printf(D_003FF9A0);
        return 0;
    }
    *(u128 *)&lp->giftag1 = 0;
    *(u128 *)&lp->giftag0 = 0;
    lp->giftag0.NLOOP = 4;
    lp->giftag1.NLOOP = nqw;
    lp->giftag1.EOP = 1;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = 0xE;
    lp->giftag1.FLG = 2;
    lp->bitbltbuf = ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)dpsm << 56);
    lp->bitbltbufaddr = 0x50;
    lp->trxpos = ((u64)x << 32) | ((u64)y << 48);
    lp->trxposaddr = 0x51;
    lp->trxreg = (u64)w | ((u64)h << 32);
    lp->trxregaddr = 0x52;
    lp->trxdiraddr = 0x53;
    lp->trxdir = 0;
    __asm__ volatile("sync");
    return 6;
}
