#include "common.h"

extern s32 thTex_Load_Conv(s32, s32, s32, s32, s32);
extern void func_002738E0(s32);
extern void func_00273690(s32, s32);

void func_002739E8(s32 a, s32 b, s32 c) {
    s32 t = thTex_Load_Conv(a, b, 0, c, 0);

    func_002738E0(a);
    func_00273690(a, t);
}

extern u32 D_003E98A0[];
extern char D_003FE610[];
extern void scePrintf(char *, ...);

u32 thTex_Get_ClutPt(s32 bits, u32 i) {
    u32 r;
    if (bits == 0x14) {
        scePrintf(D_003FE610);
        r = D_003E98A0[0];
    } else {
        r = D_003E98A0[(s32)i >> 4];
    }
    return r;
}

extern s32 D_003E98F0[];
extern s8 D_003E98B0[];
extern u8 D_003E84A0[][0x40];
extern u8 D_003E94A0[];
extern u8 D_BBB450[];
extern void pvpConv(u8 *, s32, s32, u8 *);
extern void sceGsSetDefLoadImage(u8 *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(u8 *, u8 *);
extern void sceGsSyncPath(s32, s32);

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void func_00273A88(s32 format, s32 bank) {
    s32 clut;
    s32 width;
    s32 height;
    s32 count;
    s32 pal;

    if (D_003E98F0[bank] == 0) {
        D_003E98F0[bank] = 1;
        clut = thTex_Get_ClutPt(format, bank);
        pal = D_003E98B0[bank];
        if (format == 20) {
            width = 8;
            height = 2;
            count = 16;
        } else {
            width = 16;
            height = 16;
            count = 256;
        }
        pvpConv(D_003E84A0[bank], pal, count, D_003E94A0);
        sceGsSetDefLoadImage(D_BBB450, clut, 1, 0, 0, 0, width, height);
        FlushCache(0);
        disable();
        sceGsExecLoadImage(D_BBB450, D_003E94A0);
        sceGsSyncPath(0, 0);
        __asm__ volatile("ei");
    }
}

/* the GS ALPHA register and its pixel-adding constant, as an A+D packet quadword */
typedef struct {
    u32 alpha; /* A, B, C, D, two bits each */
    s32 fix;
    u64 address;
} GsAlphaPacket;

extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern char D_003FE640[];
extern char D_003FE670[];
extern char D_003FE6A8[];

void th_alphablend(GsAlphaPacket *packet) {
    s32 a = 0;
    u32 d = 1;
    s32 c = 0;
    s32 b = 1;
    s32 fix = 0x80;

    if (njBlendSrcMode == 8) {
        switch (njBlendDstMode) {
        case 6:
            do { /* matching quirk */
            } while (0);
            break;
        case 10:
            a = 0;
            b = 2;
            break;
        }
    } else if (njBlendSrcMode == 10) {
        if (njBlendDstMode == 10) {
            a = 0;
            b = 2;
            c = 2;
        } else {
            scePrintf(D_003FE640, njBlendDstMode);
        }
    } else if (njBlendSrcMode == 11) {
        if (njBlendDstMode == 9) {
            a = 2;
            b = 2;
            c = 2;
            d = 0;
        } else {
            scePrintf(D_003FE670, njBlendDstMode);
        }
    } else {
        scePrintf(D_003FE6A8, njBlendSrcMode);
    }
    packet->address = 0x42; /* ALPHA_1 */
    packet->fix = fix;
    packet->alpha = a;
    packet->alpha = ((d << 6) | packet->alpha) | ((b << 2) | (c << 4));
}
