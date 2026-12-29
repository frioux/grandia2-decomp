/* GS register writes and 2D sprites in DMA packets. */
/* G: 8 */
#include "common.h"
#include "gs.h"

typedef struct {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Rect;

/* a decoded picture's tag */
typedef struct {
    s32 status;
} VoTag;

extern f32 movDepth;
extern volatile s32 movDispActive, movVblankCount, movOddField, movFrameStarve, movFrameSent, movFrameCount;
extern s32 movPaused;
extern char movVoBuf[];
extern VoTag *voBufGetTag(const char *, u8 **);

u32 *gsSetPrim(u32 *p, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix);
u32 *gsSetXyz(u32 *p, u32 x, u32 y, u32 z);
u32 *gsSetUv(u32 *p, u32 u, u32 v);
u32 *gsSetRgbaq(u32 *p, u32 r, u32 g, u32 b, u32 a, u32 q);

u32 *gsSpriteTex(u32 *dst, Rect *r, Rect *uv) {
    u32 *p = gsSetPrim(dst, 6, 0, 1, 0, 0, 0, 1, 0, 0);

    p = gsSetUv(p, uv->x, uv->y);
    p = gsSetXyz(p, r->x, r->y, 0);
    p = gsSetUv(p, uv->x + uv->w, uv->y + uv->h);
    p = gsSetXyz(p, r->x + r->w, r->y + r->h, (s32)movDepth);
    return p;
}

u32 *MovGsSpriteFlat(u32 *dst, Rect *r, u32 color) {
    u32 *p = gsSetPrim(dst, 6, 0, 0, 0, 0, 0, 1, 0, 0);

    p = gsSetXyz(p, r->x, r->y, 0);
    p = gsSetRgbaq(p, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24, 0);
    p = gsSetXyz(p, r->x + r->w, r->y + r->h, 0);
    return p;
}

/* Writes a DMA tag; gives where the data after it goes. */
u32 *gsDmaTag(u64 *p, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    p[0] = ((u64)spr << 63) | ((u64)(addr & 0xFFFFFFF0) << 32) | ((u64)irq << 31) | ((u64)id << 28) | ((u64)pce << 26) | (u64)qwc;
    return ((u32 *)p) + 4;
}

u32 *gsGifTag(u32 *p, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop, u32 nloop) {
    p[0] = (eop << 15) | nloop;
    p[1] = (((pre << 14) | (flg << 26)) | ((nreg << 28) | (prim << 15)));
    p[2] = regs & 0xFFFFFFFF;
    p[3] = regs >> 32;
    return p + 4;
}

u32 *gsSetReg(u32 *p, s32 reg, u64 data) {
    p[0] = data & 0xFFFFFFFF;
    p[1] = data >> 32;
    p[2] = reg;
    p[3] = 0;
    p += 4;
    return p;
}

u32 *gsNop(u32 *p) {
    return gsSetReg(p, GS_NOP, 0);
}

u32 *gsTexFlush(u32 *p) {
    return gsSetReg(p, GS_TEXFLUSH, 0);
}

u32 *gsSetTex1(u32 *p, u32 lcm, u32 mxl, u32 mmag, u32 mmin, u32 mtba, u32 l, u32 k) {
    return gsSetReg(p, GS_TEX1_1, GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k));
}

u32 *gsSetTex0(u32 *p, u32 tbp, u32 tbw, u32 psm, u32 tw, u32 th, u32 tcc, u32 tfx, u32 cbp, u32 cpsm, u32 csm,
                   u32 csa, u32 cld) {
    return gsSetReg(p, GS_TEX0_1, GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld));
}

u32 *gsSetPrim(u32 *p, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return gsSetReg(p, GS_PRIM, GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix));
}

u32 *gsSetUv(u32 *p, u32 u, u32 v) {
    return gsSetReg(p, GS_UV, GS_SET_UV(u, v));
}

u32 *gsSetRgbaq(u32 *p, u32 r, u32 g, u32 b, u32 a, u32 q) {
    return gsSetReg(p, GS_RGBAQ, GS_SET_RGBAQ(r, g, b, a, q));
}

u32 *gsSetXyz(u32 *p, u32 x, u32 y, u32 z) {
    return gsSetReg(p, GS_XYZ2, GS_SET_XYZ(x, y, z));
}

u32 *gsSetFrame(u32 *p, u32 fbp, u32 fbw, u32 psm, u32 fbmsk) {
    return gsSetReg(p, GS_FRAME_1, GS_SET_FRAME(fbp, fbw, psm, fbmsk));
}

u32 *gsSetTest(u32 *p, u32 ate, u32 atst, u32 aref, u32 afail, u32 date, u32 datm, u32 zte, u32 ztst) {
    return gsSetReg(p, GS_TEST_1, GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst));
}

u32 *gsSetScissor(u32 *p, u32 x0, u32 x1, u32 y0, u32 y1) {
    return gsSetReg(p, GS_SCISSOR_1, GS_SET_SCISSOR(x0, x1, y0, y1));
}

u32 *gsSetXyoffset(u32 *p, u32 x, u32 y) {
    return gsSetReg(p, GS_XYOFFSET_1, GS_SET_XYOFFSET(x, y));
}

u32 *gsSetPrmodecont(u32 *p, u32 ac) {
    return gsSetReg(p, GS_PRMODECONT, ac);
}

u32 *gsSetPrmode(u32 *p, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return gsSetReg(p, GS_PRMODE, GS_SET_PRMODE(iip, tme, fge, abe, aa1, fst, ctxt, fix));
}

u32 *gsSetClamp(u32 *p, u32 wms, u32 wmt, u32 minu, u32 maxu, u32 minv, u32 maxv) {
    return gsSetReg(p, GS_CLAMP_1, GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv));
}

u32 *gsSetBitbltbuf(u32 *p, u32 dbp, u32 dbw, u32 dpsm) {
    return gsSetReg(p, GS_BITBLTBUF, ((((u64)dpsm << 56) | ((u64)dbw << 48)) | ((u64)dbp << 32)));
}

u32 *gsSetTrxpos(u32 *p, u32 dir, u32 dx, u32 dy) {
    return gsSetReg(p, GS_TRXPOS, ((((u64)dir << 59) | ((u64)dy << 48)) | ((u64)dx << 32)));
}

u32 *gsSetTrxreg(u32 *p, u32 w, u32 h) {
    return gsSetReg(p, 0x52, (((u64) h) << 32) | ((u64) w));
}

u32 *gsSetTrxdir(u32 *p, u32 direction) {
    return gsSetReg(p, GS_TRXDIR, direction);
}

/* starts the GIF channel on a DMA chain */
void gsSendChain(u32 tags) {
    *(volatile u32 *)0x1000A030 = tags & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
}

/* at each vertical blank: the address of the picture to show in this field, or 0 */
s32 movVblank(s32 field) {
    u8 *picture;
    VoTag *tag;

    movOddField = field & 1;
    if (movDispActive == 0) {
        return 0;
    }
    movVblankCount++;
    tag = voBufGetTag(movVoBuf, &picture);
    if (tag == 0) {
        movFrameStarve++;
        return 0;
    }
    if (movPaused != 0) {
        return (s32)picture;
    }
    if (movOddField == 0 && tag->status == 2) {
        tag->status = 1;
        return (s32)picture;
    }
    if (movOddField != 0 && tag->status == 1) {
        if (movPaused == 0) {
            movFrameCount++;
        }
        tag->status = 0;
        movFrameSent = 1;
        return (s32)picture;
    }
    movFrameStarve = 0;
    return 0;
}
