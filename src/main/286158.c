/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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

#define D2_CHCR (*(volatile u32 *)0x1000A000)
#define D2_MADR (*(volatile u32 *)0x1000A010)
#define D2_QWC (*(volatile u32 *)0x1000A020)
void printf(const char *, ...);
extern char D_003FFAC0[];

s32 sceGsExecLoadImage(LoadImage *sp, u128 *src) {
    u32 count;

    count = 0;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003FFAC0);
            return -1;
        }
    }
    D2_QWC = 6;
    if (((u32)sp & 0x70000000) == 0x70000000) {
        D2_MADR = ((u32)sp & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u32)sp & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003FFAC0);
            return -1;
        }
    }
    D2_QWC = (s32)sp->giftag1.NLOOP;
    if (((u32)src & 0x70000000) == 0x70000000) {
        D2_MADR = ((u32)src & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u32)src & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
