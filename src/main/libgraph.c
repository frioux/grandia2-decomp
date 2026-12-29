/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_gs.h"

/* libgraph: the GS's setup, display and drawing environments, image transfers. */
/* volatile in delay slots */

#define D1_CHCR (*(volatile u32 *)0x10009000)
#define D1_MADR (*(volatile u32 *)0x10009010)
#define D1_QWC (*(volatile u32 *)0x10009020)
#define D1_TADR (*(volatile u32 *)0x10009030)
#define D2_CHCR (*(volatile u32 *)0x1000A000)
#define D2_MADR (*(volatile u32 *)0x1000A010)
#define D2_QWC (*(volatile u32 *)0x1000A020)
#define D2_TADR (*(volatile u32 *)0x1000A030)
#define VIF1_STAT (*(volatile u32 *)0x10003C00)
#define GIF_STAT (*(volatile u32 *)0x10003020)
#define VIF1_FBRST (*(volatile u32 *)0x10003C10)
#define VIF1_ERR (*(volatile u32 *)0x10003C20)
#define VIF1_FIFO (*(volatile u128 *)0x10005000)
#define GIF_CTRL (*(volatile u32 *)0x10003000)
#define GS_CSR (*(volatile u64 *)0x12001000)
/* VU0's VPU-STAT, the other unit's state */
#define READ_VPU_STAT(x) __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(x))
#define DUMP \
    { \
        printf(_sceGsSyncD1ChcrFmt, D1_CHCR); \
        printf(_sceGsSyncD1TadrFmt, D1_TADR); \
        printf(_sceGsSyncD1MadrFmt, D1_MADR); \
        printf(_sceGsSyncD1QwcFmt, D1_QWC); \
        printf(_sceGsSyncD2ChcrFmt, D2_CHCR); \
        printf(_sceGsSyncD2TadrFmt, D2_TADR); \
        printf(_sceGsSyncD2MadrFmt, D2_MADR); \
        printf(_sceGsSyncD2QwcFmt, D2_QWC); \
        printf(_sceGsSyncVif1StatFmt, VIF1_STAT); \
        printf(_sceGsSyncGifStatFmt, GIF_STAT); \
    }

sceGsGParam *sceGsGetGParam(void);
u64 GsPutIMR(u64);
void DisableIntc(s32);
void RemoveIntcHandler(s32, s32);
void SetGsCrt(s32, s32, s32);
extern sceGsGParam _sceGsGParam;
extern u128 sceGsResetPackets[];
void sceGsDefDispEnv(sceGsDispEnv *, s16, s16, s16, s16, s16);
s16 sceGszbufaddr(s16, s16, s16);
s32 sceGsSetDefDrawEnv(sceGsDrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefClear(sceGsClear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);
void sceGsPutDispEnv(sceGsDispEnv *);
s32 sceGsPutDrawEnv(sceGifTag *);
void _sceWaitVSync(void);
s64 _sceWaitVSyncCsr(void);
s32 printf(const char *, ...);
extern char _sceGsSyncPathD1Str[];
extern char _sceGsSyncD1ChcrFmt[];
extern char _sceGsSyncD1TadrFmt[];
extern char _sceGsSyncD1MadrFmt[];
extern char _sceGsSyncD1QwcFmt[];
extern char _sceGsSyncD2ChcrFmt[];
extern char _sceGsSyncD2TadrFmt[];
extern char _sceGsSyncD2MadrFmt[];
extern char _sceGsSyncD2QwcFmt[];
extern char _sceGsSyncVif1StatFmt[];
extern char _sceGsSyncGifStatFmt[];
extern char _sceGsSyncPathD2Str[];
extern char _sceGsSyncPathVif1Str[];
extern char _sceGsSyncPathVu1Str[];
extern char _sceGsSyncPathGifStr[];
extern char _sceGsLoadImageSizeStr[];
extern char _sceGsExecLoadImageSizeStr[];

void sceGsResetGraph(s16 mode, s16 inter, s16 omode, s16 ffmode) {
    sceGsGParam *gp;

    switch (mode) {
    case 0:
        gp = sceGsGetGParam();
        GS_CSR = 0x200;
        gp->inter = inter;
        gp->omode = omode;
        gp->revision = (GS_CSR >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        gp->ffmode = ffmode != 0;
        if (gp->vsyncCallbackSet != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->vsyncHandlerId);
            gp->vsyncCallbackSet = 0;
            gp->vsyncHandlerId = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        GS_CSR = 0x100;
        break;
    }
}

sceGsGParam *sceGsGetGParam(void) {
    return &_sceGsGParam;
}

void sceGsResetPath(void) {
    register u32 t __asm__("$4");

    VIF1_FBRST = 1;
    VIF1_ERR = 2;
    t = 0;
    __asm__ volatile("sync");
    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(t) : "0"(t));
    t |= 0x200;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(t));
    __asm__ volatile("sync.p");
    VIF1_FIFO = sceGsResetPackets[0];
    VIF1_FIFO = sceGsResetPackets[1];
    GIF_CTRL = 1;
}

void sceGsSetDefDBuff(sceGsDBuff *db, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear) {
    sceGsGParam *gp;
    s16 fbp;
    s32 half;

    gp = sceGsGetGParam();
    sceGsDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    if (clear != 0) {
        sceGsSetDefClear(&db->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u128 *)&db->giftag0 = 0;
    *(u128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = clear ? 14 : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = clear ? 14 : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;
    fbp = sceGszbufaddr(psm, w, h);
    if ((*(u64 *) gp & 0x0000FFFF0000FFFFLL) == 0x100000001LL || gp->inter == 0) {
        half = fbp >> 1;
        ((sceGsFbp *)&db->disp[1].dispfb)->FBP = half;
        db->draw0.frame.f.FBP = fbp >> 1;
    }
}

void sceGsSwapDBuff(sceGsDBuff *db, s32 id) {
    s32 odd = id & 1;

    sceGsPutDispEnv(&db->disp[odd]);
    if (odd != 0) {
        sceGsPutDrawEnv(&db->giftag1);
        NO_TAIL_CALL();
        return;
    }
    sceGsPutDrawEnv(&db->giftag0);
    NO_TAIL_CALL();
}

s32 sceGsSyncV(s32 mode) {
    sceGsGParam *gp;
    s64 r;

    gp = sceGsGetGParam();
    if (gp->vsyncCallbackSet == 0) {
        _sceWaitVSync();
        if (gp->inter == 1) {
            return (GS_CSR >> 13) & 1;
        }
    } else {
        r = (_sceWaitVSyncCsr() >> 13) & 1;
        if (gp->inter == 1) {
            return r;
        }
    }
    return 1;
}

s32 sceGsSyncPath(s32 mode, s32 timeout) {
    u32 cnt;
    u32 stat;
    s32 ret;

    cnt = 0;
    if (mode == 0) {
        while (D1_CHCR & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(_sceGsSyncPathD1Str);
                DUMP
                return -1;
            }
        }
        while (D2_CHCR & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(_sceGsSyncPathD2Str);
                DUMP
                return -1;
            }
        }
        while (VIF1_STAT & 0x1F000003) {
            if (cnt++ > 0x1000000) {
                printf(_sceGsSyncPathVif1Str);
                DUMP
                return -1;
            }
        }
        READ_VPU_STAT(stat);
        while (stat & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(_sceGsSyncPathVu1Str);
                DUMP
                return -1;
            }
            READ_VPU_STAT(stat);
        }
        while (GIF_STAT & 0xC00) {
            if (cnt++ > 0x1000000) {
                printf(_sceGsSyncPathGifStr);
                DUMP
                return -1;
            }
        }
        return 0;
    }
    ret = 0;
    if (D1_CHCR & 0x100) {
        ret |= 1;
    }
    if (D2_CHCR & 0x100) {
        ret |= 2;
    }
    if (VIF1_STAT & 0x1F000003) {
        ret |= 4;
    }
    READ_VPU_STAT(stat);
    if (stat & 0x100) {
        ret |= 8;
    }
    if (GIF_STAT & 0xC00) {
        ret |= 0x10;
    }
    return ret;
}

s32 sceGsSetDefLoadImage(sceGsLoadImage *lp, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h) {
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
        printf(_sceGsLoadImageSizeStr);
        return 0;
    }
    *(u128 *)&lp->giftag1 = 0;
    *(u128 *)&lp->giftag0 = 0;
    lp->giftag0.NLOOP = 4;
    lp->trxdir = 0;
    lp->giftag1.NLOOP = nqw;
    lp->giftag1.EOP = 1;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = 0xE;
    lp->bitbltbuf = ((u64)dbp << 32) | ((u64)dbw << 48) | ((u64)dpsm << 56);
    lp->bitbltbufaddr = 0x50;
    lp->trxpos = ((u64)x << 32) | ((u64)y << 48);
    lp->trxposaddr = 0x51;
    lp->trxreg = (u64)w | ((u64)h << 32);
    lp->trxregaddr = 0x52;
    lp->trxdiraddr = 0x53;
    lp->giftag1.FLG = 2;
    __asm__ volatile("sync");
    return 6;
}

s32 sceGsSetDefStoreImage(sceGsStoreImage *sp, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h) {
    sp->vifcode[0] = 0;
    sp->vifcode[1] = 0x06008000;
    sp->vifcode[2] = 0x13000000;
    sp->vifcode[3] = 0x50000006;
    *(u128 *)&sp->giftag = 0;
    sp->giftag.NLOOP = 5;
    sp->giftag.EOP = 1;
    sp->giftag.NREG = 1;
    sp->giftag.REGS0 = 0xE;
    sp->bitbltbuf.d = (u64)sbp | ((u64)sbw << 16) | ((u64)spsm << 24);
    sp->bitbltbufaddr = 0x50;
    sp->trxpos = (u64)x | ((u64)y << 16);
    sp->trxposaddr = 0x51;
    sp->trxreg.d = (u64)w | ((u64)h << 32);
    sp->trxregaddr = 0x52;
    sp->finish = 0;
    sp->finishaddr = 0x61;
    sp->trxdir = 1;
    sp->trxdiraddr = 0x53;
    __asm__ volatile("sync");
    return sizeof(sceGsStoreImage) >> 4;
}

s32 sceGsExecLoadImage(sceGsLoadImage *sp, u128 *src) {
    u32 count;

    count = 0;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(_sceGsExecLoadImageSizeStr);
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
            printf(_sceGsExecLoadImageSizeStr);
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
