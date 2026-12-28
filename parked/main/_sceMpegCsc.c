/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* volatile in delay slots */
/* score 180: the order the registers are saved in, mbWidth and mbHeight are
 * read, and the registers of the DMA writes */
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
s32 _sceMpegCscSingle(u32, s32);
s32 _sceMpegIpuCmd(u32);
s32 _sceMpegDoCallback();
inline void ExitHandler(void);
typedef struct  {
    volatile s32 done;
    u32 dstAddr;
    u32 qwc;
    u32 mbs;
} SceMpegCscState;
typedef struct  {
    u32 addr;
    u8 pad4[8];
    s32 mbWidth;
    s32 mbHeight;
} SceMpegPicture;
extern s32 _sceMpegCscError;
extern SceMpegCscState _sceMpegCscState;

s32 AddDmacHandler(s32, s32 (*)(void), s32);
void func_002A5620(s32);
void func_002A55B8(s32);
void RemoveDmacHandler(s32, s32);
void _sceMpegError(char *);
s32 _sceMpegCscMulti(u32 addr, s32 mbs);


void _sceMpegCsc(SceMpegPicture *picture) {
    s32 cmd[8];
    SceMpegSys *s;
    s32 n;
    u32 src;
    sceMpeg *mp;
    u32 masked;

    cmd[0] = 2;
    mp = _sceMpegCurMp;
    s = mp->sys;
    n = picture->mbHeight;
    n = picture->mbWidth * n;
    /* the third argument only puts mp in a0 from the start */
    _sceMpegDoCallback(mp, cmd, mp);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    _sceMpegIpuCmd(0);
    src = picture->addr;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    masked = src & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B410 = masked;
    *(volatile u32 *)0x1000B420 = n * 0x18;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (n < 0x400) {
        _sceMpegCscSingle(s->imageAddr, n);
    } else {
        _sceMpegCscMulti(s->imageAddr, n);
    }
    cmd[0] = 3;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
}
