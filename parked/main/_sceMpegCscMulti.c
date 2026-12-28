/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* volatile in delay slots */
/* score 220: the address of _sceMpegCscState and 0xFFC0 are in each other's
 * registers, and one shift comes before the lui */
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
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    *((volatile u32 *) 0x1000B010) = addr & 0x0FFFFFFF;
    *((volatile u32 *) 0x1000B020) = n;
    *((volatile u32 *) 0x1000B000) = 0x100;
    _sceMpegIpuCmd(qwc | 0x70000000);
    cmd[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
    while (((*((volatile u32 *) 0x1000B000)) >> 8) & 1) {
    }
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
}

inline static void ExitHandler(void) {
    asm volatile("sync");
    asm volatile("ei");
}
typedef struct  {
    s32 done;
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

s32 func_002A4770(s32, s32 (*)(void), s32);
s32 func_002A5620();
void func_002A55B8(s32);
void RemoveDmacHandler(s32, s32);
void _sceMpegError(char *);
s32 _sceMpegCscFromHandler(void);

void _sceMpegCscMulti(u32 addr, s32 mbs) {
    s32 cmd[8];
    s32 id;
    s32 first;
    first = mbs - 0x3FF;
    _sceMpegCscState.done = 0;
    _sceMpegCscState.dstAddr = (addr + first * 0x400) & 0x0FFFFFFF;
    _sceMpegCscState.qwc = 0xFFC0;
    _sceMpegCscState.mbs = 0x3FF;
    _sceMpegCscError = 0;
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    id = func_002A4770(3, _sceMpegCscFromHandler, 0);
    *((volatile u32 *) 0x1000E010) = 8;
    func_002A5620(3);
    *((volatile u32 *) 0x1000B010) = addr & 0x0FFFFFFF;
    *((volatile u32 *) 0x1000B020) = first * 0x40;
    *((volatile u32 *) 0x1000B000) = 0x100;
    *((volatile u32 *) 0x10002000) = first | 0x70000000;
    cmd[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
    while ((*((volatile s32 *) (&_sceMpegCscState.done))) < 2) {
    }
    if (_sceMpegCscError != 0) {
        _sceMpegError(STR_004001F8);
    }
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    func_002A55B8(3);
    RemoveDmacHandler(3, id);
}
