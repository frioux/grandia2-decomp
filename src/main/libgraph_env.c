/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_gs.h"

/* libgraph: reading an image back from the GS, display and drawing environments. */
/* volatile in delay slots */

#define D1_CHCR (*(volatile u32 *)0x10009000)
#define D1_MADR (*(volatile u32 *)0x10009010)
#define D1_QWC (*(volatile u32 *)0x10009020)
#define D2_CHCR (*(volatile u32 *)0x1000A000)
#define D2_MADR (*(volatile u32 *)0x1000A010)
#define D2_QWC (*(volatile u32 *)0x1000A020)
#define VIF1_STAT (*(volatile u32 *)0x10003C00)
#define VIF1_FBRST (*(volatile u32 *)0x10003C10)
#define VIF1_FIFO (*(volatile u128 *)0x10005000)
#define GIF_CTRL (*(volatile u32 *)0x10003000)
#define GS_PMODE (*(volatile u64 *)0x12000000)
#define GS_SMODE2 (*(volatile u64 *)0x12000020)
#define GS_DISPFB1 (*(volatile u64 *)0x12000070)
#define GS_DISPLAY1 (*(volatile u64 *)0x12000080)
#define GS_DISPFB2 (*(volatile u64 *)0x12000090)
#define GS_DISPLAY2 (*(volatile u64 *)0x120000A0)
#define GS_BGCOLOR1 (*(volatile u64 *)0x120000C0)
#define GS_BGCOLOR (*(volatile u64 *)0x120000E0)
#define GS_CSR (*(volatile u64 *)0x12001000)
#define GS_BUSDIR (*(volatile u64 *)0x12001040)
/* VU0's VPU-STAT, the other unit's state */
#define MAGH(w) (((w) + 2559) / (w))

sceGsGParam *sceGsGetGParam(void);
u64 GsPutIMR(u64);
void sceGsDefDispEnv(sceGsDispEnv *, s16, s16, s16, s16, s16);
s16 sceGszbufaddr(s16, s16, s16);
s32 sceGsSetDefDrawEnv(sceGsDrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefClear(sceGsClear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);
void sceGsPutDispEnv(sceGsDispEnv *);
s32 sceGsPutDrawEnv(sceGifTag *);
s32 printf(const char *, ...);
u64 GsGetIMR(void);
extern const u128 _sceGsMskPath3Clear;
extern char _sceGsDefDispEnvOmodeFmt[];
extern char _sceGsPutDrawEnvStr[];
extern char _sceGsStoreImageDmaTimeoutStr[];
extern char _sceGsStoreImageGsTimeoutStr[];
extern char _sceGsStoreImageRecvTimeoutStr[];
extern char _sceGsStoreImageVif1TimeoutStr[];

s32 sceGsExecStoreImage(sceGsStoreImage *sp, u128 *dstaddr) {
    union { u128 q; u8 b[16]; } tmp;
    s32 w;
    s32 h;
    s32 h2;
    s32 psm;
    s32 bytes;
    s32 rest;
    s32 qwc;
    s32 odd;
    s32 pad;
    s32 size;
    u64 imr;
    s32 i;
    u32 count;

    pad = 0;
    odd = 0;
    qwc = 0;
    rest = 0;
    count = 0;
    w = sp->trxreg.f.RRW;
    psm = sp->bitbltbuf.f.SPSM;
    h = sp->trxreg.f.RRH;
    h2 = 0;
    switch (psm) {
    case 0x00:
    case 0x30:
        bytes = w * h * 4;
        odd = bytes & 0xF;
        rest = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xFFFFFFF8;
        if (odd == 0) {
            h2 = h;
            pad = 0;
        } else {
            h2 = (h + 3) & 0x1FFC;
            size = (w * h2) >> 2;
            pad = size - qwc - rest - 1;
        }
        break;
    case 0x01:
    case 0x31:
        bytes = w * h * 3;
        odd = bytes & 0xF;
        rest = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xFFFFFFF8;
        if (odd == 0) {
            h2 = h;
            pad = 0;
        } else {
            h2 = (h + 15) & 0x1FF0;
            size = (w * h2 * 3) >> 4;
            pad = size - qwc - rest - 1;
        }
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        bytes = w * h * 2;
        odd = bytes & 0xF;
        rest = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xFFFFFFF8;
        if (odd == 0) {
            h2 = h;
            pad = 0;
        } else {
            h2 = (h + 7) & 0xFFFFFFF8;
            size = (w * h2) >> 3;
            pad = size - qwc - rest - 1;
        }
        break;
    case 0x13:
    case 0x1B:
        bytes = w * h;
        odd = bytes & 0xF;
        rest = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xFFFFFFF8;
        if (odd == 0) {
            h2 = h;
            pad = 0;
        } else {
            h2 = (h + 7) & 0xFFFFFFF8;
            size = (w * h2) >> 4;
            pad = size - qwc - rest - 1;
        }
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        bytes = (w * h) >> 1;
        odd = bytes & 0xF;
        rest = (bytes >> 4) & 7;
        qwc = (bytes >> 4) & 0xFFFFFFF8;
        if (odd == 0) {
            h2 = h;
            pad = 0;
        } else {
            h2 = (h + 7) & 0xFFFFFFF8;
            size = (w * h2) >> 5;
            pad = size - qwc - rest - 1;
        }
        break;
    }
    if (odd) {
        *(u64 *)((u32)&sp->trxreg | 0x20000000) = (u64)(s32)sp->trxreg.f.RRW | ((u64)h2 << 32);
    }
    while (D1_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(_sceGsStoreImageDmaTimeoutStr);
            return -1;
        }
    }
    imr = GsPutIMR(GsGetIMR() | 0x200);
    GS_CSR = 2;
    D1_QWC = 7;
    if (((u32)sp & 0x70000000) == 0x70000000) {
        D1_MADR = ((u32)sp & 0x0FFFFFFF) | 0x80000000;
    } else {
        D1_MADR = (u32)sp & 0x0FFFFFFF;
    }
    D1_CHCR = 0x101;
    while (D1_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(_sceGsStoreImageDmaTimeoutStr);
            return -1;
        }
    }
    while (!(GS_CSR & 2)) {
        if (count++ > 0x1000000) {
            printf(_sceGsStoreImageGsTimeoutStr);
            VIF1_FIFO = _sceGsMskPath3Clear;
            return -1;
        }
    }
    VIF1_STAT = 0x800000;
    GS_BUSDIR = 1;
    if (qwc) {
        D1_QWC = qwc;
        if (((u32)dstaddr & 0x70000000) == 0x70000000) {
            D1_MADR = ((u32)dstaddr & 0x0FFFFFFF) | 0x80000000;
        } else {
            D1_MADR = (u32)dstaddr & 0x0FFFFFFF;
        }
        D1_CHCR = 0x100;
        while (D1_CHCR & 0x100) {
            if (count++ > 0x1000000) {
                printf(_sceGsStoreImageRecvTimeoutStr);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
    }
    for (i = 0; i < rest; i++) {
        while (!(VIF1_STAT & 0x1F000000)) {
            if (count++ > 0x1000000) {
                printf(_sceGsStoreImageVif1TimeoutStr);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        dstaddr[qwc + i] = VIF1_FIFO;
    }
    if (odd) {
        while (!(VIF1_STAT & 0x1F000000)) {
            if (count++ > 0x1000000) {
                printf(_sceGsStoreImageVif1TimeoutStr);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        tmp.q = VIF1_FIFO;
        for (i = 0; i < odd; i++) {
            ((u8 *)&dstaddr[qwc + rest])[i] = tmp.b[i];
        }
        for (i = 0; i < pad; i++) {
            while (!(VIF1_STAT & 0x1F000000)) {
                if (count++ > 0x1000000) {
                    printf(_sceGsStoreImageVif1TimeoutStr);
                    GS_CSR = 0x100;
                    GS_BUSDIR = 0;
                    GIF_CTRL = 1;
                    VIF1_FBRST = 1;
                    return -1;
                }
            }
            tmp.q = VIF1_FIFO;
        }
    }
    VIF1_STAT = 0;
    GS_BUSDIR = 0;
    GsPutIMR(imr);
    GS_CSR = 2;
    VIF1_FIFO = _sceGsMskPath3Clear;
    return 0;
}

void sceGsDefDispEnv(sceGsDispEnv *disp, s16 psm, s16 w, s16 h, s16 dx, s16 dy) {
    sceGsGParam *gp;

    gp = sceGsGetGParam();
    disp->pmode = 0x66;
    if (gp->inter != 0) {
        if (gp->ffmode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((u64) (psm & 0xF) << 15) | ((u64) (((w + 63) >> 6) & 0x3F) << 9);
    if (gp->omode == 2) {
        if (gp->inter == 1) {
            disp->display = ((u64) (MAGH(w) - 1) << 23) | ((u64) (gp->ffmode ? h * 2 - 1 : h - 1) << 44) | (((u64) (dx * MAGH(w)) + 0x27C) & 0xFFF) | ((u64) ((dy + 50) & 0xFFF) << 12) | ((u64) (MAGH(w) * w - 1) << 32);
        } else {
            disp->display = ((u64) (MAGH(w) - 1) << 23) | ((u64) (h - 1) << 44) | (((u64) (dx * MAGH(w)) + 0x27C) & 0xFFF) | ((u64) ((dy + 25) & 0xFFF) << 12) | ((u64) (MAGH(w) * w - 1) << 32);
        }
    } else if (gp->omode == 3) {
        if (gp->inter == 1) {
            disp->display = ((u64) (MAGH(w) - 1) << 23) | ((u64) (gp->ffmode ? h * 2 - 1 : h - 1) << 44) | (((u64) (dx * MAGH(w)) + 0x290) & 0xFFF) | ((u64) ((dy + 72) & 0xFFF) << 12) | ((u64) (MAGH(w) * w - 1) << 32);
        } else {
            disp->display = ((u64) (MAGH(w) - 1) << 23) | ((u64) (h - 1) << 44) | (((u64) (dx * MAGH(w)) + 0x290) & 0xFFF) | ((u64) ((dy + 36) & 0xFFF) << 12) | ((u64) (MAGH(w) * w - 1) << 32);
        }
    } else {
        printf(_sceGsDefDispEnvOmodeFmt, gp->omode);
    }
    disp->bgcolor = 0;
}

void sceGsPutDispEnv(sceGsDispEnv *disp) {
    if (sceGsGetGParam()->revision == 1) {
        GS_PMODE = disp->pmode;
        GS_DISPFB1 = disp->dispfb;
        GS_DISPLAY1 = disp->display;
        GS_BGCOLOR1 = disp->bgcolor;
    } else {
        GS_PMODE = disp->pmode;
        GS_SMODE2 = disp->smode2;
        GS_DISPFB2 = disp->dispfb;
        GS_DISPLAY2 = disp->display;
        GS_BGCOLOR = disp->bgcolor;
    }
}

s16 sceGszbufaddr(s16 psm, s16 w, s16 h) {
    sceGsGParam *gp;
    s32 fbw;
    s32 fbh;

    gp = sceGsGetGParam();
    fbw = (w + 63) / 64;
    if (psm & 2) {
        fbh = (h + 63) / 64;
    } else {
        fbh = (h + 31) / 32;
    }
    if ((*(u64 *)gp & 0x0000FFFF0000FFFFLL) == 1) {
        return fbw * fbh;
    }
    return fbw * fbh * 2;
}

s32 sceGsSetDefDrawEnv(sceGsDrawEnv *draw, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm) {
    draw->frameaddr = 0x4C;
    draw->frame.d = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw->zbufaddr = 0x4E;
    if (ztest == 0) {
        draw->zbuf = (u64)sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->zbuf = (u64)sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw->xyoffsetaddr = 0x18;
    draw->xyoffset = (((u64)2048 - (s16)(w >> 1)) << 4) | (((u64)2048 - (s16)(h >> 1)) << 36);
    draw->scissoraddr = 0x40;
    draw->scissor = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont |= 1;
    draw->colclampaddr = 0x46;
    draw->colclamp |= 1;
    draw->dtheaddr = 0x45;
    if (psm & 2) {
        draw->dthe |= 1;
    } else {
        draw->dthe &= ~1;
    }
    draw->testaddr = 0x47;
    draw->test = ztest ? ((u64)(ztest & 3) << 17) | 0x10000 : 0x30000;
    __asm__ volatile("sync");
    return 8;
}

s32 sceGsSetDefClear(sceGsClear *clear, s16 ztest, s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b, u8 a, u32 z) {
    clear->testaaddr = 0x47;
    clear->testa = 0x30000;
    clear->primaddr = 0;
    clear->prim = 6;
    clear->rgbaqaddr = 1;
    clear->rgbaq = (u64)r | ((u64)g << 8) | ((u64)b << 16) | ((u64)a << 24) | ((u64)0x3F800000 << 32);
    clear->xyz2a = (u64)(x << 4) | ((u64)(y << 4) << 16) | ((u64)z << 32);
    clear->xyz2aaddr = 5;
    clear->xyz2baddr = 5;
    clear->xyz2b = (u64)((x + w) << 4) | ((u64)((y + h) << 4) << 16) | ((u64)z << 32);
    clear->testbaddr = 0x47;
    if (ztest) {
        clear->testb = ((u64)(ztest & 3) << 17) | 0x10000;
    } else {
        clear->testb = 0x30000;
    }
    __asm__ volatile("sync");
    return 6;
}

s32 sceGsPutDrawEnv(sceGifTag *sp) {
    u32 count;

    count = 0;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(_sceGsPutDrawEnvStr);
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
