/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct sceIpuDmaEnv {
    u32 d4madr;
    u32 d4tadr;
    u32 d4qwc;
    u32 d4chcr;
    u32 d3madr;
    u32 d3qwc;
    u32 d3chcr;
    u32 ipubp;
    u32 ipuctrl;
} sceIpuDmaEnv;

typedef struct SceMpegCallback {
    s32 (*func)(void *mp, void *cbdata, void *anyData);
    void *data;
} SceMpegCallback;

typedef struct SceMpegStrCallback {
    u64 key;
    u64 mask;
    s32 (*func)(void *mp, void *cbdata, void *anyData);
    void *data;
} SceMpegStrCallback;

typedef struct SceMpegSys {
    s32 isEnd;
    s32 sequenceFramenum;
    s32 outputState;
    SceMpegCallback callbacks[7];
    SceMpegStrCallback *strCallbacks;
    s32 strCallbackCount;
    sceIpuDmaEnv ipuDmaEnv;
    s32 ptsGapSet;
    u8 pad74[4];
    s64 ptsGap;
    s32 lastPts;
    u8 pad84[4];
    s64 fieldCount;
    s32 ptsInterpCount;
    s32 decodeModeI;
    s32 decodeModeP;
    s32 decodeModeB;
    s32 countI;
    s32 countP;
    s32 countB;
    s32 readyFramenum;
    s32 outputCsc;
    s32 frameCenterOffset[6];
    s32 displayWidth;
    s32 displayHeight;
    s32 firstFieldStructure;
    u32 imageAddr;
    s32 imageWidth;
    s32 imageHeight;
    s32 imageSize;
    s32 unkE8;
    u8 padEC[4];
    s64 nextPts;
    s32 nextPtsState;
    void *frameBuf[3];
} SceMpegSys;

typedef struct sceMpeg {
    s32 width;
    s32 height;
    s32 frameCount;
    u8 padC[4];
    s64 pts;
    s64 dts;
    s64 flags;
    s64 pts2nd;
    s64 dts2nd;
    s64 flags2nd;
    SceMpegSys *sys;
} sceMpeg;

typedef struct SceMpegPicture {
    u32 addr;
    s32 width;
    s32 height;
    s32 mbWidth;
    s32 mbHeight;
    u8 pad14[4];
    s64 pts;
    s64 dts;
    s32 ref;
    s32 pictureCodingType;
    s32 pictureStructure;
    s32 progressiveSequence;
    s32 progressiveFrame;
    s32 topFieldFirst;
    s32 repeatFirstField;
    s32 frameCenterOffset[6];
    s32 displayHorizontalSize;
    s32 displayVerticalSize;
    u8 pad64[4];
} SceMpegPicture;
extern sceMpeg *_sceMpegCurMp;
extern s32 picture_structure;
void _sceMpegCopyRaw8(SceMpegPicture *img) {
    SceMpegSys *st;
    u32 src;
    u32 dst;
    u32 d;
    s32 size;
    s32 qwc;
    s32 step;
    s32 passes;
    s32 i;
    s32 j;

    st = _sceMpegCurMp->sys;
    src = img->addr & 0x0FFFFFFF;
    dst = st->imageAddr & 0x0FFFFFFF;
    if (picture_structure == 3 || st->imageHeight == 0) {
        size = img->mbHeight * 0x180;
        qwc = size >> 4;
        if (st->imageHeight != 0) {
            step = (st->imageHeight >> 4) * 0x180;
        } else {
            step = size;
        }
        passes = 1;
    } else {
        step = (st->imageHeight >> 4) * 0xC0;
        size = (img->mbHeight >> 1) * 0x180;
        passes = 2;
        qwc = size >> 4;
    }
    for (j = 0; j < passes; j++) {
        d = dst;
        for (i = 0; i < img->mbWidth; i++) {
            (*(volatile u32 *)(0x1000D480)) = 0;
            (*(volatile u32 *)(0x1000D410)) = src;
            (*(volatile u32 *)(0x1000D420)) = qwc;
            (*(volatile u32 *)(0x1000D400)) = 0x101;
            while ((*(volatile u32 *)(0x1000D400)) & 0x100) {
            }
            (*(volatile u32 *)(0x1000D080)) = 0;
            (*(volatile u32 *)(0x1000D010)) = d;
            (*(volatile u32 *)(0x1000D020)) = qwc;
            (*(volatile u32 *)(0x1000D000)) = 0x100;
            while ((*(volatile u32 *)(0x1000D000)) & 0x100) {
            }
            while ((*(volatile u32 *)(0x1000D020)) != 0) {
            }
            d += step;
            src += size;
        }
        dst += st->imageSize * 0xC0;
    }
}
