/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
/* volatile in delay slots */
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
extern sceMpeg *_sceMpegCurMp;
struct sceMpeg;
void _sceMpegError(s32);
void _sceMpegPrintError(s32);
typedef struct {
    s32 a;
    s32 b;
} Arg;
void _sceMpegDoCallback(sceMpeg *, Arg *);
void _sceMpegError(s32 arg0) {
    Arg s;
    if (_sceMpegCurMp != ((void *)0) && _sceMpegCurMp->sys != ((void *)0) && _sceMpegCurMp->sys->callbacks[0].func != 0) {
        s.b = arg0;
        s.a = 0;
        _sceMpegDoCallback(_sceMpegCurMp, &s);
    } else {
        _sceMpegPrintError(arg0);
    }
}

typedef struct {
    u64 tag;
    u64 pad;
} Tag;

extern Tag _sceMpegIpuToTags[];

/* Sends the bit stream to the IPU through a chain of DMA tags. */
void _sceMpegSendBsChain(u32 addr, s32 size) {
    Tag *tag;
    s32 n;
    s32 id;
    u32 hi;

    tag = (Tag *)(((u32)_sceMpegIpuToTags & 0x0FFFFFFF) | 0x20000000);
    while (size > 0) {
        n = (size > 0xFFF40) ? 0xFFF40 : size;
        hi = addr & 0x0FFFFFFF;
        id = 0;
        size -= n;
        if (size != 0) {
            id = 3;
        }
        tag->tag = ((u64)hi << 32) | ((u64)id << 28) | (u32)((n + 15) / 16);
        addr += n;
        tag++;
    }
    *(volatile u32 *)0x1000B430 = (u32)_sceMpegIpuToTags & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B400 = 0x105;
}
