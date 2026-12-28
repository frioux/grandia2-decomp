/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

typedef struct tD_CHCR {
    u32 DIR : 1;
    u32 p0 : 1;
    u32 MOD : 2;
    u32 ASP : 2;
    u32 TTE : 1;
    u32 TIE : 1;
    u32 STR : 1;
    u32 p1 : 7;
    u32 TAG : 16;
} tD_CHCR;

typedef struct sceDmaChan {
    tD_CHCR chcr;
    u32 p0[3];
    void *madr;
    u32 p1[3];
    u32 qwc;
    u32 p2[3];
    void *tadr;
    u32 p3[3];
    void *as0;
    u32 p4[3];
    void *as1;
    u32 p5[3];
    u32 p6[4];
    u32 p7[4];
    void *sadr;
    u32 p8[3];
} sceDmaChan;
extern sceDmaChan *_impure_ptr;
void _free_r(sceDmaChan *, s32);
void func_0029A410(s32 arg0) {
    _free_r(_impure_ptr, arg0);
}
