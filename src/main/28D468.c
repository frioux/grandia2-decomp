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
extern sceMpeg *D_003F8B9C;
extern s32 D_003F8DE8;
extern s32 D_003F8DEC;
extern s32 D_003F8DDC;
extern s32 D_003F8DE0;
extern s32 D_003F8DE4;
extern s32 D_003F8DF0;
extern s32 D_003F8DF4;
extern s32 D_003F94F0;
extern s32 D_003F94F4;
extern s32 D_003F94F8;
struct sceMpeg;
void func_0028D070(void);
u32 func_0028CC38(s32);
void func_0028D468(void);
void func_0028D468(void) {
    s32 *p0 = &D_003F8DDC;
    s32 *p1 = &D_003F8DE0;
    s32 *p2 = &D_003F8DE4;
    s32 *p3 = &D_003F8DE8;
    s32 *p4 = &D_003F8DEC;
    s32 *p5 = &D_003F8DF0;
    s32 *p6 = &D_003F8DF4;

    D_003F8B9C->sys->unkE8 = 0;
    D_003F94F0 = D_003F94F4 + 1;
    D_003F94F8 = 1;
    *p0 = func_0028CC38(1);
    *p1 = func_0028CC38(5);
    *p2 = func_0028CC38(6);
    func_0028CC38(1);
    *p3 = func_0028CC38(6);
    *p4 = func_0028CC38(6);
    *p5 = func_0028CC38(1);
    *p6 = func_0028CC38(1);
    func_0028D070();
}
