/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

struct SceMpegPicture;
struct sceMpeg;
s32 _sceMpegCheckImageBuf(struct SceMpegPicture *);
void _sceMpegCopyRaw8(struct SceMpegPicture *);
void _sceMpegCsc(struct SceMpegPicture *);
void _sceMpegGetTimeStamp(struct SceMpegPicture *, s64 *, s64 *, s64 *);
void _sceMpegSetPictureReady(void);
void _writeFrame(struct SceMpegPicture *);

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
extern u32 _sceMpegFieldCountTable[16];
void _writeFrame(SceMpegPicture *a) {
    SceMpegSys *s;

    s = _sceMpegCurMp->sys;
    _sceMpegGetTimeStamp(a, &_sceMpegCurMp->pts, &_sceMpegCurMp->dts, &_sceMpegCurMp->flags);
    s->lastPts = _sceMpegCurMp->pts;
    s->fieldCount = _sceMpegFieldCountTable[(s32)(_sceMpegCurMp->flags >> 5) & 0xF];
    s->displayWidth = a->displayHorizontalSize;
    s->displayHeight = a->displayVerticalSize;
    s->frameCenterOffset[0] = a->frameCenterOffset[0];
    s->frameCenterOffset[1] = a->frameCenterOffset[1];
    s->frameCenterOffset[2] = a->frameCenterOffset[2];
    s->frameCenterOffset[3] = a->frameCenterOffset[3];
    s->frameCenterOffset[4] = a->frameCenterOffset[4];
    s->frameCenterOffset[5] = a->frameCenterOffset[5];
    if (_sceMpegCheckImageBuf(a) == 0) {
        return;
    }
    if (a->ref != 1) {
        return;
    }
    if (s->outputCsc != 0) {
        _sceMpegCsc(a);
    } else {
        _sceMpegCopyRaw8(a);
    }
    _sceMpegSetPictureReady();
}
