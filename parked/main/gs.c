#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00276B38(u64 *p, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    *p = DMA_SET_TAG(qwc, pce, id, irq, addr & ~0xF, spr);
    return (u32 *)p + 4;
}

u32 *func_00276B90(u32 *p, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop, u32 nloop) {
    p[0] = (eop << 15) | nloop;
    p[1] = (pre << 14) | (nreg << 28) | (flg << 26) | (prim << 15);
    p[2] = regs & 0xFFFFFFFF;
    p[3] = regs >> 32;
    return p + 4;
}

u32 *func_00276BE8(u32 *p, s32 reg, u64 data) {
    p[2] = reg;
    p[3] = 0;
    p[0] = data & 0xFFFFFFFF;
    p[1] = data >> 32;
    return p + 4;
}

u32 *func_00276C18(u32 *p) {
    return gsSetReg(p, GS_NOP, 0);
}

u32 *func_00276C38(u32 *p) {
    return gsSetReg(p, GS_TEXFLUSH, 0);
}

u32 *func_00276C58(u32 *p, u32 lcm, u32 mxl, u32 mmag, u32 mmin, u32 mtba, u32 l, u32 k) {
    return gsSetReg(p, GS_TEX1_1, GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k));
}

u32 *func_00276CC0(u32 *p, u32 tbp, u32 tbw, u32 psm, u32 tw, u32 th, u32 tcc, u32 tfx, u32 cbp, u32 cpsm, u32 csm,
                   u32 csa, u32 cld) {
    return gsSetReg(p, GS_TEX0_1, GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld));
}

u32 *func_00276D60(u32 *p, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return gsSetReg(p, GS_PRIM, GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix));
}

u32 *func_00276DE8(u32 *p, u32 u, u32 v) {
    return gsSetReg(p, GS_UV, GS_SET_UV(u, v));
}

u32 *func_00276E18(u32 *p, u32 r, u32 g, u32 b, u32 a, u32 q) {
    return gsSetReg(p, GS_RGBAQ, GS_SET_RGBAQ(r, g, b, a, q));
}

u32 *func_00276E68(u32 *p, u32 x, u32 y, u32 z) {
    return gsSetReg(p, GS_XYZ2, GS_SET_XYZ(x, y, z));
}

u32 *func_00276EA0(u32 *p, u32 fbp, u32 fbw, u32 psm, u32 fbmsk) {
    return gsSetReg(p, GS_FRAME_1, GS_SET_FRAME(fbp, fbw, psm, fbmsk));
}

u32 *func_00276EE8(u32 *p, u32 ate, u32 atst, u32 aref, u32 afail, u32 date, u32 datm, u32 zte, u32 ztst) {
    return gsSetReg(p, GS_TEST_1, GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst));
}

u32 *func_00276F60(u32 *p, u32 x0, u32 x1, u32 y0, u32 y1) {
    return gsSetReg(p, GS_SCISSOR_1, GS_SET_SCISSOR(x0, x1, y0, y1));
}

u32 *func_00276FA0(u32 *p, u32 x, u32 y) {
    return gsSetReg(p, GS_XYOFFSET_1, GS_SET_XYOFFSET(x, y));
}

u32 *func_00276FD0(u32 *p, u32 ac) {
    return gsSetReg(p, GS_PRMODECONT, ac);
}

u32 *func_00276FF8(u32 *p, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return gsSetReg(p, GS_PRMODE, GS_SET_PRMODE(iip, tme, fge, abe, aa1, fst, ctxt, fix));
}

u32 *func_00277070(u32 *p, u32 wms, u32 wmt, u32 minu, u32 maxu, u32 minv, u32 maxv) {
    return gsSetReg(p, GS_CLAMP_1, GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv));
}

u32 *func_002770D0(u32 *p, u32 dbp, u32 dbw, u32 dpsm) {
    return gsSetReg(p, GS_BITBLTBUF, GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm));
}

u32 *func_00277100(u32 *p, u32 dir, u32 dx, u32 dy) {
    return gsSetReg(p, GS_TRXPOS, GS_SET_TRXPOS(0, 0, dx, dy, dir));
}

u32 *func_00277130(u32 *p, u32 w, u32 h) {
    return gsSetReg(p, GS_TRXREG, GS_SET_TRXREG(w, h));
}

u32 *func_00277160(u32 *p, u32 direction) {
    return gsSetReg(p, GS_TRXDIR, direction);
}

/* starts the GIF channel on a DMA chain */
void func_00277188(u32 tags) {
    *(volatile u32 *)0x1000A030 = tags & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
}
