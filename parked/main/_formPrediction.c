/* score 2550: same code; registers of the second half (the disc keeps x and the half-pel bit in t9, dy in s5). */
/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"
#include "sce_mpeg.h"

typedef struct {
    u8 *dst;
    s32 x;
    s32 rows0;
    s32 rows1;
    s32 stride;
    u8 *src0;
    u8 *src1;
} PredArg;
typedef void (*PredFunc)(void *);
extern u8 *_sceMpegSprPred;
extern SceMpegMbSlots _sceMpegMbSlots;
extern PredFunc _sceMpegPredYFuncs[];
extern PredFunc _sceMpegPredCFuncs[];

/* Queue one prediction for the current macroblock: the blocks of src to fetch
 * and the arguments and routines that build the luma and chroma from them. */
#define LY(a) ((a) + sfield + yoff + y)
#define CY(a) ((a) + sfield + yoff2 + (y >> 1))
#define XX (x + (dx >> 1))
#define CX ((x >> 1) + (dx >> 1))
#define HX xh
#define HY yh
#define BB buf
#define SPLITB(o) c->src0 = buf + ((cbx - bx) * 2 + (cby - by)) * 0x180 + ((yy << 3) + 0x100); c->src1 = buf + ((cbx - bx) * 2 + (cby - by)) * 0x180 + ((yy << 3) + 0x400)
#define XXX (x + (dx >> 1))
#define CXX ((x >> 1) + (dx >> 1))
void _formPrediction(SceMpegPicture *src, s32 sfield, s32 dfield, s32 yoff, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 fieldFlag, s32 avg) {
    s32 n = _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount;
    PredArg *l = (PredArg *)&_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predArgA[n];
    PredArg *c = (PredArg *)&_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predArgB[n];
    u8 *pred = _sceMpegSprPred;
    s32 xh, yh, lumaFunc;
    s32 xx, yy, bx, by, mb;
    s32 cbx, cby;
    s32 yoff2, h2;
    u8 *buf;

    xx = XXX;
    if (fieldFlag) {
        yy = LY((dy >> 1) << 1);
    } else {
        yy = LY(dy >> 1);
    }
    bx = xx >> 4;
    by = yy >> 4;
    mb = bx * src->mbHeight + by;
    yy -= by << 4;
    l->x = xx - (bx << 4);
    l->dst = pred + ((dfield + yoff) << 5);
    HX = dx & 1;
    HY = dy & 1;


    if (HY) {
        if (yy + (h << fieldFlag) >= 16) {
            l->rows0 = (16 >> fieldFlag) - (yy >> fieldFlag) - 1;
            l->rows1 = h - l->rows0;
        } else {
            l->rows0 = h;
            l->rows1 = 0;
        }
    } else {
        if (yy + (h << fieldFlag) > 16) {
            l->rows0 = (16 >> fieldFlag) - (yy >> fieldFlag);
            l->rows1 = h - l->rows0;
        } else {
            l->rows0 = h;
            l->rows1 = 0;
        }
    }


    buf = _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predBuf + n * 0x600; lumaFunc = (avg << 2) | (HX << 1) | HY;
    l->src1 = buf + ((yy << 4) + 0x300);
    l->src0 = buf + (yy << 4);
    l->stride = 16 << fieldFlag;
    dx /= 2;
    yoff2 = yoff >> 1;
    xx = CXX;
    dy /= 2;
    h2 = h >> 1;
    if (fieldFlag) {
        yy = CY((dy >> 1) << 1);
    } else {
        yy = CY(dy >> 1);
    }
    cbx = xx >> 3;
    cby = yy >> 3;
    yy -= cby << 3;
    c->x = xx - (cbx << 3);
    c->dst = pred + (((dfield + yoff2) << 4) + 0x200);
    HX = dx & 1;
    HY = dy & 1;


    if (HY) {
        if (yy + (h2 << fieldFlag) >= 8) {
            c->rows0 = (8 >> fieldFlag) - (yy >> fieldFlag) - 1;
            c->rows1 = h2 - c->rows0;
        } else {
            c->rows0 = h2;
            c->rows1 = 0;
        }
    } else {
        if (yy + (h2 << fieldFlag) > 8) {
            c->rows0 = (8 >> fieldFlag) - (yy >> fieldFlag);
            c->rows1 = h2 - c->rows0;
        } else {
            c->rows0 = h2;
            c->rows1 = 0;
        }
    }


    c->stride = 8 << fieldFlag;
    SPLITB(0);
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcA[n] = (u8 *)src->addr + mb * 0x180;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predFuncA[n] = _sceMpegPredYFuncs[lumaFunc];
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcB[n] = (u8 *)src->addr + (mb + src->mbHeight) * 0x180;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predFuncB[n] = _sceMpegPredCFuncs[(avg << 2) | (HX << 1) | HY];
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount++;
}
