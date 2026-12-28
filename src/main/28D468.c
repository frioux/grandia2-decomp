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
extern s32 _sceMpegGopSec;
extern s32 _sceMpegGopFrame;
extern s32 drop_flag;
extern s32 hour;
extern s32 minute;
extern s32 closed_gop;
extern s32 broken_link;
extern s32 Temporal_Reference_Base;
extern s32 True_Framenum_max;
extern s32 Temporal_Reference_GOP_Reset;
struct sceMpeg;
void _extensionAndUserData(void);
u32 _getBits(s32);
void _groupOfPicturesHeader(void);
void _groupOfPicturesHeader(void) {
    s32 *p0 = &drop_flag;
    s32 *p1 = &hour;
    s32 *p2 = &minute;
    s32 *p3 = &_sceMpegGopSec;
    s32 *p4 = &_sceMpegGopFrame;
    s32 *p5 = &closed_gop;
    s32 *p6 = &broken_link;

    _sceMpegCurMp->sys->unkE8 = 0;
    Temporal_Reference_Base = True_Framenum_max + 1;
    Temporal_Reference_GOP_Reset = 1;
    *p0 = _getBits(1);
    *p1 = _getBits(5);
    *p2 = _getBits(6);
    _getBits(1);
    *p3 = _getBits(6);
    *p4 = _getBits(6);
    *p5 = _getBits(1);
    *p6 = _getBits(1);
    _extensionAndUserData();
}
