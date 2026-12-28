/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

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

#define D2_CHCR (*(volatile u32 *)0x1000A000)
#define D2_MADR (*(volatile u32 *)0x1000A010)
#define D2_QWC (*(volatile u32 *)0x1000A020)
void printf(const char *, ...);
extern char D_003FFD08[];

s32 sceGsPutDrawEnv(GifTag *sp) {
    u32 count;

    count = 0;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003FFD08);
            return -1;
        }
    }
    D2_QWC = (s32)sp->NLOOP + 1;
    if (((u32)sp & 0x70000000) == 0x70000000) {
        D2_MADR = ((u32)sp & 0x0FFFFFFF) | 0x80000000;
    } else {
        D2_MADR = (u32)sp & 0x0FFFFFFF;
    }
    D2_CHCR = 0x101;
    return 0;
}
