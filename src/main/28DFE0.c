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
struct SceMpegPicture;
struct sceMpeg;
s64 __muldi3(s64, s64);
void _sceMpegGetTimeStamp(struct SceMpegPicture *, s64 *, s64 *, s64 *);
void _sceMpegGetTimeStamp(SceMpegPicture *arg0, s64 *arg1, s64 *arg2, s64 *arg3) {
    SceMpegSys *s;
    s32 s6;
    s32 s0;
    s64 s2;
    s32 s7;
    s32 s1;
    s64 t;

    s = _sceMpegCurMp->sys;
    if (s->ptsGapSet != 0 && arg0->pts < 0 && (s7 = s->lastPts) >= 0) {
        s0 = s->fieldCount;
        s2 = s0 & 1;
        t = __muldi3(s2, s->ptsGap & 1);
        s6 = s->ptsInterpCount;
        s1 = __muldi3(t, s6 & 1);
        *arg1 = s7 + ((s32)(__muldi3(s->ptsGap, s0) >> 1) + s1);
        if (__muldi3(s2, s->ptsGap & 1) != 0) {
            s->ptsInterpCount = s6 + 1;
        }
    } else {
        *arg1 = arg0->pts;
    }
    if (s->nextPtsState == 2 && s->nextPts >= 0) {
        *arg1 = s->nextPts;
        s->nextPtsState = 0;
        s->nextPts = -1;
    }
    *arg2 = arg0->dts;
    *arg3 = ((s64)arg0->progressiveSequence << 8) | ((s64)arg0->progressiveFrame << 7) | ((s64)arg0->topFieldFirst << 6) | ((s64)arg0->repeatFirstField << 5) | ((s64)arg0->pictureStructure << 3) | (s64)arg0->pictureCodingType;
}
