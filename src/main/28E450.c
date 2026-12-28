/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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
void _sceMpegCscSingle(u32, s32);
void _sceMpegIpuCmd(u32);
void _sceMpegDoCallback(sceMpeg *, s32 *);
void _sceMpegCscSingle(u32 addr, s32 qwc) {
    s32 cmd[8];
    s32 n;

    n = qwc << 6;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x1000B010 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B020 = n;
    *(volatile u32 *)0x1000B000 = 0x100;
    _sceMpegIpuCmd(qwc | 0x70000000);
    cmd[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
}

static inline void ExitHandler(void) {
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}

/* a picture too large for one DMA transfer is converted in two pieces */
typedef struct {
    volatile s32 done;
    u32 dstAddr;
    u32 qwc;
    u32 mbs;
} SceMpegCscState;

extern s32 _sceMpegCscError;
extern SceMpegCscState _sceMpegCscState;

s32 _sceMpegCscFromHandler(void) {
    *(volatile u32 *)0x1000E010 = 8;
    if (*(volatile u32 *)0x1000B020 != 0 || (*(volatile u32 *)0x1000B000 & 0x100)) {
        _sceMpegCscError = 1;
        return 0;
    }
    if (_sceMpegCscState.done == 0) {
        *(volatile u32 *)0x1000B010 = _sceMpegCscState.dstAddr;
        *(volatile u32 *)0x1000B020 = _sceMpegCscState.qwc;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = _sceMpegCscState.mbs | 0x70000000;
    }
    _sceMpegCscState.done++;
    ExitHandler();
    return 0;
}
