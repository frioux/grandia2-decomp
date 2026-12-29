/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_mpeg.h"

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

extern sceMpeg *_sceMpegCurMp;
struct SceMpegPicture;
struct sceMpeg;
s32 _sceMpegCheckImageBuf(struct SceMpegPicture *);
void _sceMpegError(s32);
s32 sprintf(char *, const char *, ...);
extern char _sceMpegBufTooSmallFmt[];
s32 _sceMpegCheckImageBuf(SceMpegPicture *arg0) {
    char buf[0x100];
    SceMpegSys *m;
    s32 ok;

    m = _sceMpegCurMp->sys;
    if (m->imageHeight != 0) {
        ok = m->imageWidth >= arg0->width && m->imageHeight >= arg0->height;
    } else {
        ok = m->imageSize >= arg0->mbWidth * arg0->mbHeight;
    }
    if (!ok) {
        sprintf(buf, _sceMpegBufTooSmallFmt, arg0->width, arg0->height);
        _sceMpegError(buf);
    }
    return ok;
}
