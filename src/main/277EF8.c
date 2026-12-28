#include "common.h"

struct MovReadBuf;
struct MovTimeStamp;
struct ViBuf;
struct VideoDec;
struct sceMpeg;
void func_00277EF0(void *);
s32 func_00278028(u8 *, s32, u8 *, s32, u8 *, s32, u8 *, s32);
void func_002783B0(u8 *, u32 *, u32 *, u32 *, u32 *);
void func_002783B8(u8 *, s32);
s32 func_00278430(struct VideoDec *, s64, s64, s32, s32);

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

typedef struct MovTimeStamp {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovTimeStamp;

typedef struct MovDmaTag {
    u64 tag;
    u64 pad;
} MovDmaTag;

typedef struct ViBuf {
    u8 *data;
    MovDmaTag *tag;
    s32 n;
    s32 dmaStart;
    s32 dmaN;
    s32 readBytes;
    s32 buffSize;
    u32 env[9];
    s32 sema;
    s32 isActive;
    s64 totalBytes;
    MovTimeStamp *ts;
    s32 nTs;
    s32 countTs;
    s32 wtTs;
} ViBuf;

typedef struct VideoDec {
    sceMpeg mpeg;
    ViBuf vibuf;
    s32 state;
    s32 unkAC;
    s32 dmacHandlerId;
    s32 intcHandlerId;
} VideoDec;
extern VideoDec D_003F3698;

typedef struct MovReadBuf {
    u8 data[0x180000];
    s32 put;
    s32 count;
    s32 size;
} MovReadBuf;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    s64 unk10;
    s64 unk18;
} Req;
extern u8 D_003FE900[];
s32 func_00277EF8(s32 arg0, Req *arg1, MovReadBuf *arg2) {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    s32 off;
    u32 n;
    u32 rest;
    u32 left;
    s32 r;

    off = arg1->unk8;
    rest = arg1->unkC;
    n = (u32)(arg2->data + arg2->size) - off;
    if (rest < n) {
        n = rest;
    }
    left = rest - n;
    func_002783B0(&D_003F3698, &a, &b, &c, &d);
    r = func_00278028((a & 0x0FFFFFFF) | 0x20000000, b, (c & 0x0FFFFFFF) | 0x20000000, d, off, n, arg2, left);
    if (r > 0) {
        if (func_00278430(&D_003F3698, arg1->unk10, arg1->unk18, a, r) == 0) {
            func_00277EF0(D_003FE900);
        }
    }
    func_002783B8(&D_003F3698, r);
    return r > 0;
}
