/* The renderer: depth values. */
#include "common.h"

typedef struct {
    f32 v[6];
} E;

extern u32 thPolyVtxBufferUsed;
extern u8 thPolyVtxBuffer[];
extern char D_003FDE40[];
extern void scePrintf(char *, ...);

f32 thDepthBias(f32 fparg0) {
    return fparg0 + 65535.0f;
}

f32 thInvDepth2D(f32 v) {
    if (v != 0.0f) {
        v = -(1.0f / v);
    } else {
        v = 0.0f;
    }
    /* both arms are the same; the disc still compares */
    if (v >= -30000.0f) {
        v += 65535.0f;
    } else {
        v += 65535.0f;
    }
    return v;
}

f32 thInvDepth(f32 x) {
    x = x != 0.0f ? -(1.0f / x) : 0.0f;
    return x + 65535.0f;
}

void thPointsInvDepth6(f32 *out, E *e, s32 n) {
    s32 i;

    *out = e->v[2] = thInvDepth(e->v[2]);
    e++;
    for (i = 1; i < n; i++) {
        e->v[2] = thInvDepth(e->v[2]);
        e++;
    }
}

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
