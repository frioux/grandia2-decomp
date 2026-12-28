/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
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
extern s32 _sceMpegBitsStale;
extern u32 _sceMpegBfr;
extern s32 _sceMpegIncnt;
extern s32 _sceMpegIpuCmdInvalidatesBfr[16];
struct sceMpeg;
u32 _getBits(s32);
void _sceMpegCallNodata(s32);
s64 _sceMpegIpuReadCmd(void);
static inline void ipu_wait(void) {
    s32 i = 0;

    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        if (i++ > 5000) {
            _sceMpegCallNodata((s32)_sceMpegCurMp);
            i = 0;
        }
    }
}
u32 _getBits(s32 n) {
    u32 v, c;

    ipu_wait();
    if (_sceMpegBitsStale != 0 || _sceMpegIncnt < n) {
        *(volatile u32 *)0x10002000 = 0x40000000;
        _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[4];
        _sceMpegBfr = _sceMpegIpuReadCmd();
    }
    _sceMpegIncnt = 32;
    v = _sceMpegBfr >> (32 - n);
    c = n | 0x40000000;
    *(volatile u32 *)0x10002000 = c;
    _sceMpegBitsStale = _sceMpegIpuCmdInvalidatesBfr[c >> 28];
    _sceMpegBfr = _sceMpegIpuReadCmd();
    return v;
}
