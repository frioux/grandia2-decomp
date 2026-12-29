#include "common.h"

extern f32 thInvDepth(f32);
extern u32 thPolyVtxBufferUsed;
extern u8 thPolyVtxBuffer[];
extern char D_003FDE40[];
extern void scePrintf(char *, ...);

void thPointsInvDepth4(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    if (arg1 > 0) {
        var_s1 = arg1;
        do {
            var_s1 -= 1;
            *(f32 *)((u8 *)(var_s0) + 8) = thInvDepth(*(f32 *)((u8 *)(var_s0) + 8));
            var_s0 += 0x10;
        } while (var_s1 != 0);
    }
}

u8 *__th_get_polyvtx_buff_pt(u32 size) {
    u8 *start;
    u32 used = thPolyVtxBufferUsed;
    if ((used + size) > 0x1387F) {
        scePrintf(D_003FDE40, used, size, 0x13880);
        for (;;) {
        }
    }
    thPolyVtxBufferUsed += size;
    start = &thPolyVtxBuffer[thPolyVtxBufferUsed - size];
    thPolyVtxBufferUsed = thPolyVtxBufferUsed; /* needed to match */
    return start;
}
