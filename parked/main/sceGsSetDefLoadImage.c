/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 1445 */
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
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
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

void printf(const char *, ...);
extern char D_003FF9A0[];

s32 sceGsSetDefLoadImage(LoadImage *sp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h) {
    s32 size;

    size = 0;
    switch (dpsm) {
    case 0x00:
    case 0x30:
        size = (w * h) >> 2;
        break;
    case 0x01:
    case 0x31:
        size = (w * h * 3) >> 4;
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        size = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        size = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        size = (w * h) >> 5;
        break;
    }
    if (size > 0x7FFF) {
        printf(D_003FF9A0);
        return 0;
    }
    *(u128 *)&sp->giftag1 = 0;
    *(u128 *)&sp->giftag0 = 0;
    sp->giftag0.NLOOP = 4;
    sp->giftag0.EOP = 1;
    sp->giftag0.NREG = 1;
    sp->giftag0.REGS0 = 0xE;
    sp->giftag1.NLOOP = size;
    sp->giftag1.EOP = 1;
    sp->giftag1.FLG = 2;
    sp->bitbltbufaddr = 0x50;
    sp->bitbltbuf = ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)dpsm << 56);
    sp->trxposaddr = 0x51;
    sp->trxpos = ((u64)x << 32) | ((u64)y << 48);
    sp->trxregaddr = 0x52;
    sp->trxreg = (u64)w | ((u64)h << 32);
    sp->trxdiraddr = 0x53;
    sp->trxdir = 0;
    __asm__ volatile("sync");
    return sizeof(LoadImage) >> 4;
}
