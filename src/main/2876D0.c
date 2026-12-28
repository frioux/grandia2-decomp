/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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

typedef struct SceMpegStrType {
    u64 pattern;
    u64 mask;
} SceMpegStrType;
extern SceMpegStrType _sceMpegStrTypeTable[10];
struct sceMpeg;
u64 _sceMpegStrTypeToId(u32, u64);
s32 sceMpegAddStrCallback(struct sceMpeg *, u32, u64, void *, void *);
s32 sceMpegAddStrCallback(sceMpeg *obj, u32 reg, u64 data, void *a3, void *a4) {
    SceMpegSys *s;
    SceMpegStrCallback *e;
    u64 key;
    s32 ret;
    s32 i;

    ret = 0;
    s = obj->sys;
    e = s->strCallbacks;
    key = _sceMpegStrTypeToId(reg, data);
    for (i = 0; i < s->strCallbackCount; i++) {
        if (key == e[i].key) {
            ret = (s32)e[i].func;
            break;
        }
    }
    if (i < 64) {
        s->strCallbackCount++;
        e[i].key = key;
        e[i].data = a4;
        e[i].func = a3;
        e[i].mask = _sceMpegStrTypeTable[reg].mask;
    }
    return ret;
}
