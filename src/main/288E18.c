#include "common.h"

struct sceMpeg;
void func_0028D070(void);
u32 func_0028CC38(s32);
void func_00288F70(struct sceMpeg *);
void func_00288CC8(s32);
void func_0028C6A8(u32);
void func_0028C6D8(void);
void func_002893A0(s32, s32);
void func_00288E18(void);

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
extern u8 D_003F8C80[64];
extern u8 D_003F8C40[64];
extern s32 D_003F8CE0;
extern s32 D_003F8CE4;
extern s32 D_003F8CF0;
extern s32 D_003F8CF4;
extern s32 D_003F8CF8;
extern s32 D_003F8CFC;
extern s32 D_003F8D00;
extern s32 D_003F9460;
extern s32 D_003F9464;
extern char D_003FFE48[];
void func_00288E18(void) {
    u32 v;
    s32 t;
    u32 *p;

    D_003F8B9C->sys->firstFieldStructure = 0;
    v = func_0028CC38(0x20);
    D_003F8CF4 = v & 0xF;
    D_003F8CF0 = (v >> 4) & 0xF;
    t = (v >> 8) & 0xFFF;
    D_003F8CE4 = t;
    D_003F8CE0 = v >> 20;
    if (t > 0xAF0) {
        func_00288CC8(D_003FFE48);
    }
    v = func_0028CC38(0x1E);
    D_003F8D00 = v & 1;
    D_003F8CFC = (v >> 1) & 0x3FF;
    D_003F8CF8 = v >> 12;
    p = &D_003F9460;
    if ((*p = func_0028CC38(1)) != 0) {
        func_0028C6D8();
        func_0028C6A8(0x50000000);
        func_0028C6D8();
    } else {
        func_002893A0(0x50000000, D_003F8C40);
    }
    p = &D_003F9464;
    if ((*p = func_0028CC38(1)) != 0) {
        func_0028C6D8();
        func_0028C6A8(0x58000000);
        func_0028C6D8();
    } else {
        func_002893A0(0x58000000, D_003F8C80);
    }
    func_0028D070();
    func_00288F70(D_003F8B9C);
}
