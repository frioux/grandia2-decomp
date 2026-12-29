/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* volatile in delay slots */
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
struct sceMpeg;
void _sceMpegCscSingle(u32, s32);
void _sceMpegIpuCmd(u32);
s32 _sceMpegDoCallback(sceMpeg *, s32 *);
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

typedef struct  {
    volatile s32 count;
    u32 addr;
    u32 size;
    u32 limit;
} Transfer;
/* keep: D_003F9580 */ /* the colour conversion state, seen as another type */
extern Transfer D_003F9580;
extern s32 _sceMpegCscError;
extern char D_004001F8[];

s32 AddDmacHandler(s32, void *, s32);
s32 EnableDmac(s32);
s32 DisableDmac(s32);
s32 RemoveDmacHandler(s32, s32);
s32 _sceMpegError(char *);

void _sceMpegCscMulti(u8 *data, s32 size) {
    s32 new_var;
    s32 rest;
    s32 id;
    s32 event[6];
    rest = size - 0x3FF;
    new_var = 0x3FF;
    D_003F9580.count = (_sceMpegCscError = 0);
    D_003F9580.addr = ((u32) (data + (64 * (16 * (size - new_var))))) & 0xFFFFFFF;
    D_003F9580.size = 0xFFC0;
    D_003F9580.limit = new_var;
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    id = AddDmacHandler(3, _sceMpegCscFromHandler, 0);
    *((volatile u32 *) 0x1000E010) = 8;
    EnableDmac(3);
    *((volatile u32 *) 0x1000B010) = ((u32) data) & 0xFFFFFFF;
    *((volatile u32 *) 0x1000B020) = rest << 6;
    *((volatile u32 *) 0x1000B000) = 0x100;
    *((volatile u32 *) 0x10002000) = (size - new_var) | 0x70000000;
    event[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, event);
    while (D_003F9580.count < 2) {
    }
    if (_sceMpegCscError != 0) {
        _sceMpegError(D_004001F8);
    }
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}

void _sceMpegCsc(SceMpegPicture *picture) {
    s32 cmd[8];
    SceMpegSys *s;
    s32 n;
    u32 src;
    u32 masked;

    n = picture->mbWidth * picture->mbHeight;
    s = *(SceMpegSys *volatile *) &_sceMpegCurMp->sys;
    *(volatile s32 *) cmd = 2;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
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
        _sceMpegCscMulti((u8 *) s->imageAddr, n);
    }
    cmd[0] = 3;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
}
