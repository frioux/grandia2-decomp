#ifndef GS_H
#define GS_H

#include "common.h"

/* Register numbers and layouts of the Graphics Synthesizer's A+D packed
   format, as in Sony's libgraph. */

#define GS_PRIM 0x00
#define GS_RGBAQ 0x01
#define GS_UV 0x03
#define GS_XYZ2 0x05
#define GS_TEX0_1 0x06
#define GS_CLAMP_1 0x08
#define GS_TEX1_1 0x14
#define GS_XYOFFSET_1 0x18
#define GS_PRMODECONT 0x1A
#define GS_PRMODE 0x1B
#define GS_TEXFLUSH 0x3F
#define GS_SCISSOR_1 0x40
#define GS_TEST_1 0x47
#define GS_FRAME_1 0x4C
#define GS_BITBLTBUF 0x50
#define GS_TRXPOS 0x51
#define GS_TRXREG 0x52
#define GS_TRXDIR 0x53
#define GS_NOP 0x7F

#define GS_BITS(value, at) ((u64)(value) << (at))

#define GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u64)(prim) | GS_BITS(iip, 3) | GS_BITS(tme, 4) | GS_BITS(fge, 5) | GS_BITS(abe, 6) | GS_BITS(aa1, 7) \
     | GS_BITS(fst, 8) | GS_BITS(ctxt, 9) | GS_BITS(fix, 10))
#define GS_SET_PRMODE(iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    (GS_BITS(iip, 3) | GS_BITS(tme, 4) | GS_BITS(fge, 5) | GS_BITS(abe, 6) | GS_BITS(aa1, 7) | GS_BITS(fst, 8) \
     | GS_BITS(ctxt, 9) | GS_BITS(fix, 10))
#define GS_SET_RGBAQ(r, g, b, a, q) ((u64)(r) | GS_BITS(g, 8) | GS_BITS(b, 16) | GS_BITS(a, 24) | GS_BITS(q, 32))
#define GS_SET_UV(u, v) ((u64)(u) | GS_BITS(v, 16))
#define GS_SET_XYZ(x, y, z) ((u64)(x) | GS_BITS(y, 16) | GS_BITS(z, 32))
#define GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp) | GS_BITS(tbw, 14) | GS_BITS(psm, 20) | GS_BITS(tw, 26) | GS_BITS(th, 30) | GS_BITS(tcc, 34) \
     | GS_BITS(tfx, 35) | GS_BITS(cbp, 37) | GS_BITS(cpsm, 51) | GS_BITS(csm, 55) | GS_BITS(csa, 56) \
     | GS_BITS(cld, 61))
#define GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u64)(lcm) | GS_BITS(mxl, 2) | GS_BITS(mmag, 5) | GS_BITS(mmin, 6) | GS_BITS(mtba, 9) | GS_BITS(l, 19) \
     | GS_BITS(k, 32))
#define GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | GS_BITS(wmt, 2) | GS_BITS(minu, 4) | GS_BITS(maxu, 14) | GS_BITS(minv, 24) | GS_BITS(maxv, 34))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk) ((u64)(fbp) | GS_BITS(fbw, 16) | GS_BITS(psm, 24) | GS_BITS(fbmsk, 32))
#define GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u64)(ate) | GS_BITS(atst, 1) | GS_BITS(aref, 4) | GS_BITS(afail, 12) | GS_BITS(date, 14) | GS_BITS(datm, 15) \
     | GS_BITS(zte, 16) | GS_BITS(ztst, 17))
#define GS_SET_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | GS_BITS(x1, 16) | GS_BITS(y0, 32) | GS_BITS(y1, 48))
#define GS_SET_XYOFFSET(x, y) ((u64)(x) | GS_BITS(y, 32))
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | GS_BITS(sbw, 16) | GS_BITS(spsm, 24) | GS_BITS(dbp, 32) | GS_BITS(dbw, 48) | GS_BITS(dpsm, 56))
#define GS_SET_TRXPOS(sx, sy, dx, dy, dir) \
    ((u64)(sx) | GS_BITS(sy, 16) | GS_BITS(dx, 32) | GS_BITS(dy, 48) | GS_BITS(dir, 59))
#define GS_SET_TRXREG(w, h) ((u64)(w) | GS_BITS(h, 32))

#define DMA_SET_TAG(qwc, pce, id, irq, addr, spr) \
    ((u64)(qwc) | GS_BITS(pce, 26) | GS_BITS(id, 28) | GS_BITS(irq, 31) | GS_BITS(addr, 32) | GS_BITS(spr, 63))

#endif
