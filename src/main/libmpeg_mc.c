/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: motion compensation, up to _formPrediction (in assembly). */
#include "common.h"
#include "sce_mpeg.h"

extern s32 _sceMpegRefDmaTags;
extern s32 Fault_Flag;
extern s32 mb_width;
extern s32 picture_structure;
extern SceMpegMbSlots _sceMpegMbSlots;
void _formPrediction(s32 src, s32 sfield, s32 dfield, s32 yoff, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 fieldFlag, s32 avg);
void _calcDMV(s32 *dmv, s32 *dmvector, s32 mvx, s32 mvy);
extern s32 Second_Field;
extern s32 picture_coding_type;

void _formPredictions(s32 bx, s32 by, s32 mbType, s32 motionType, s32 *pmv, s32 *mvfs, s32 *dmvector);

s32 _motionCompensation(s32 MBA, s32 dct, s32 mbType, s32 motionType, s32 *pmv, s32 *mvfs, s32 *dmvector) {
    s32 x;
    s32 y;
    s32 bx;
    s32 by;
    s32 id;
    s32 intra;
    s32 i;
    s32 n;
    u64 *p;
    SceMpegPicture *f;

    x = MBA % mb_width;
    y = MBA / mb_width;
    bx = x * 16;
    by = y * 16;
    intra = mbType & 1;
    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predPending = 0;
    } else {
        if ((u32)(motionType - 1) >= 3) {
            _sceMpegErrorf(STR_003FFF60, motionType);
            Fault_Flag = 1;
            return 0;
        }
        _formPredictions(bx, by, mbType, motionType, pmv, mvfs, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        n = _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount;
        p = (u64 *)((_sceMpegRefDmaTags & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < n; i++) {
            id = (i == n - 1) ? 0 : 3;
            p[0] = ((u64)((u32)_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcA[i] & 0x0FFFFFFF) << 32) | 0x30000030;
            p[2] = ((u64)((u32)_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcB[i] & 0x0FFFFFFF) << 32) | ((u64)id << 28) | 0x30;
            p += 4;
        }
        __asm__ volatile("sync");
        *(volatile u32 *)0x1000D480 = (u32)_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predBuf;
        *(volatile u32 *)0x1000D430 = _sceMpegRefDmaTags;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predPending = 1;
    }
    if (dct == 1 && (mbType & 2)) {
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].dctType = dct;
    } else {
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].dctType = 0;
    }
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].intra = intra;
    if (picture_structure == 3) {
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].dst = (u8 *)_sceMpegCurFrame->addr + (x * _sceMpegCurFrame->mbHeight + y) * 0x180;
    } else {
        f = (picture_structure == 2) ? _sceMpegCurBottom : _sceMpegCurTop;
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].dst = (u8 *)f->addr + (x * f->mbHeight + y) * 0x180;
    }
    return 1;
}

void _formPredictions(s32 bx, s32 by, s32 mbType, s32 motionType, s32 *pmv, s32 *mvfs, s32 *dmvector) {
    s32 dmv[2][2];
    s32 pred[2][2];
    s32 sel;
    s32 avg;
    s32 currentfield;
    s32 one;
    s32 two;

    one = 1;
    avg = 0;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount = 0;
    if ((mbType & 8) || picture_coding_type == 2) {
        if (picture_structure == 3) {
            if (motionType == 2 || !(mbType & 8)) {
                _formPrediction(_sceMpegFwdRefFrame, 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
            } else if (motionType == one) {
                _formPrediction(_sceMpegFwdRefFrame, mvfs[0], 0, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                _formPrediction(_sceMpegFwdRefFrame, mvfs[2], 1, 0, 8, bx, by, pmv[4], pmv[5] >> 1, one, 0);
            } else if (motionType == 3) {
                _calcDMV(&dmv[0][0], dmvector, pmv[0], pmv[1] >> 1);
                _formPrediction(_sceMpegFwdRefFrame, 0, 0, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                _formPrediction(_sceMpegFwdRefFrame, 1, 0, 0, 8, bx, by, dmv[0][0], dmv[0][1], one, one);
                _formPrediction(_sceMpegFwdRefFrame, 1, 1, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                _formPrediction(_sceMpegFwdRefFrame, 0, 1, 0, 8, bx, by, dmv[1][0], dmv[1][1], one, one);
            } else {
                _sceMpegErrorf(STR_003FFF88, motionType);
            }
        } else {
            two = 2;
            currentfield = (picture_structure == 2);
            sel = 0;
            pred[0][0] = _sceMpegFwdRefTop;
            pred[0][1] = _sceMpegFwdRefBottom;
            pred[1][0] = _sceMpegBwdRefTop;
            pred[1][1] = _sceMpegBwdRefBottom;
            if (picture_coding_type == two && Second_Field != 0) {
                sel = (currentfield != mvfs[0]);
            }
            if (motionType == 1 || !(mbType & 8)) {
                _formPrediction(pred[sel][mvfs[0]], 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
            } else if (motionType == 2) {
                _formPrediction(pred[sel][mvfs[0]], 0, 0, 0, 8, bx, by, pmv[0], pmv[1], 0, 0);
                sel = 0;
                if (picture_coding_type == 2 && Second_Field != 0 && currentfield != mvfs[2]) {
                    sel = 1;
                }
                _formPrediction(pred[sel][mvfs[2]], 0, 0, 8, 8, bx, by, pmv[4], pmv[5], 0, 0);
            } else if (motionType == 3) {
                sel = 0;
                if (Second_Field != 0) {
                    sel = 1;
                }
                _calcDMV(&dmv[0][0], dmvector, pmv[0], pmv[1]);
                _formPrediction(pred[0][currentfield], 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
                _formPrediction(pred[sel][!currentfield], 0, 0, 0, 16, bx, by, dmv[0][0], dmv[0][1], 0, 1);
            } else {
                _sceMpegErrorf(STR_003FFFA8, motionType);
            }
        }
        avg = 1;
    }
    if (mbType & 4) {
        if (picture_structure == 3) {
            one = 1;
            if (motionType == 2) {
                _formPrediction(_sceMpegBwdRefFrame, 0, 0, 0, 16, bx, by, pmv[2], pmv[3], 0, avg);
            } else {
                _formPrediction(_sceMpegBwdRefFrame, mvfs[1], 0, 0, 8, bx, by, pmv[2], pmv[3] >> 1, one, avg);
                _formPrediction(_sceMpegBwdRefFrame, mvfs[3], 1, 0, 8, bx, by, pmv[6], pmv[7] >> 1, one, avg);
            }
        } else if (motionType == 1) {
            _formPrediction(!mvfs[1] ? _sceMpegBwdRefTop : _sceMpegBwdRefBottom, 0, 0, 0, 16, bx, by, pmv[2], pmv[3], 0, avg);
        } else if (motionType == 2) {
            _formPrediction(!mvfs[1] ? _sceMpegBwdRefTop : _sceMpegBwdRefBottom, 0, 0, 0, 8, bx, by, pmv[2], pmv[3], 0, avg);
            _formPrediction(!mvfs[3] ? _sceMpegBwdRefTop : _sceMpegBwdRefBottom, 0, 0, 8, 8, bx, by, pmv[6], pmv[7], 0, avg);
        } else {
            _sceMpegErrorf(STR_003FFFC8, motionType);
        }
    }
}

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
extern PredFunc _sceMpegPredYFuncs[];
extern PredFunc _sceMpegPredCFuncs[];

/* Queue one prediction for the current macroblock: the blocks of src to fetch
 * and the arguments and routines that build the luma and chroma from them. */
void _formPrediction(s32 src, s32 sfield, s32 dfield, s32 yoff, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 fieldFlag, s32 avg) {
    s32 n = _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount;
    PredArg *l = (PredArg *)&_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predArgA[n];
    PredArg *c = (PredArg *)&_sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predArgB[n];
    u8 *pred = _sceMpegSprPred;
    s32 xh, yh, lumaFunc;
    s32 xx, yy, bx, by, mb;
    s32 cbx, cby;
    s32 yoff2, h2, cdx, cdy; /* the chroma plane's offset, height and vector */
    u8 *buf;

    xx = (dx >> 1) + x;
    if (fieldFlag) {
        yy = ((dy >> 1) << 1) + sfield + yoff + y;
    } else {
        yy = (dy >> 1) + sfield + yoff + y;
    }
    bx = xx >> 4;
    by = yy >> 4;
    mb = bx * ((SceMpegPicture *)src)->mbHeight + by;
    yy -= by << 4;
    xh = dx & 1;
    yh = dy & 1;
    l->x = xx - (bx << 4);
    l->dst = pred + ((dfield + yoff) << 5);

    if (yh) {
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

    buf = _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predBuf + n * 0x600;
    l->src0 = buf + (yy << 4);
    l->src1 = buf + ((yy << 4) + 0x300);
    l->stride = 16 << fieldFlag;
    lumaFunc = (avg << 2) | (xh << 1) | yh;
    cdx = dx / 2;
    yoff2 = yoff >> 1;
    xx = (cdx >> 1) + (x >> 1);
    cdy = dy / 2;
    h2 = h >> 1;
    if (fieldFlag) {
        yy = ((cdy >> 1) << 1) + sfield + yoff2 + (y >> 1);
    } else {
        yy = (cdy >> 1) + sfield + yoff2 + (y >> 1);
    }
    cbx = xx >> 3;
    cby = yy >> 3;
    yy -= cby << 3;
    xh = cdx & 1;
    yh = cdy & 1;
    c->x = xx - (cbx << 3);
    c->dst = pred + (((dfield + yoff2) << 4) + 0x200);

    if (yh) {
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

    c->src0 = buf + ((cbx - bx) * 2 + (cby - by)) * 0x180 + ((yy << 3) + 0x100);
    c->src1 = buf + ((cbx - bx) * 2 + (cby - by)) * 0x180 + ((yy << 3) + 0x400);
    c->stride = 8 << fieldFlag;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcA[n] = (u8 *)((SceMpegPicture *)src)->addr + mb * 0x180;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predFuncA[n] = _sceMpegPredYFuncs[lumaFunc];
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predSrcB[n] = (u8 *)((SceMpegPicture *)src)->addr + (mb + ((SceMpegPicture *)src)->mbHeight) * 0x180;
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predFuncB[n] = _sceMpegPredCFuncs[(avg << 2) | (xh << 1) | yh];
    _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].predCount++;
}
