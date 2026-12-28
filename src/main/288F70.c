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

typedef struct SceMpegHeap {
    u32 base;
    u32 size;
    u32 cur;
    u32 mark;
} SceMpegHeap;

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

typedef struct SceMpegPicture {
    u32 addr;
    s32 width;
    s32 height;
    s32 mbWidth;
    s32 mbHeight;
    u8 pad14[4];
    s64 pts;
    s64 dts;
    s32 ref;
    s32 pictureCodingType;
    s32 pictureStructure;
    s32 progressiveSequence;
    s32 progressiveFrame;
    s32 topFieldFirst;
    s32 repeatFirstField;
    s32 frameCenterOffset[6];
    s32 displayHorizontalSize;
    s32 displayVerticalSize;
    u8 pad64[4];
} SceMpegPicture;
extern SceMpegPicture D_003F8E10;
extern SceMpegPicture D_003F8E78;
extern SceMpegPicture D_003F8EE0;
extern SceMpegPicture D_003F8F48;
extern SceMpegPicture D_003F8FB0;
extern SceMpegPicture D_003F9018;
extern SceMpegPicture D_003F9080;
extern SceMpegPicture D_003F90E8;
extern SceMpegPicture D_003F9150;
extern s32 D_003F8CCC;
extern s32 D_003F8CD0;
extern s32 D_003F8CD4;
extern s32 D_003F8CD8;
extern s32 D_003F8CE0;
extern s32 D_003F8CE4;
extern s32 D_003F8CE8;
extern s32 D_003F8CEC;
extern s32 D_003F8D08;
extern s32 D_003F8D0C;
extern s32 D_003F8D2C;
extern s32 D_003F8D6C;
extern s32 D_003F8D74;
extern s32 D_003F8D88;
extern s32 D_003F9470;
struct SceMpegHeap;
struct SceMpegPicture;
struct sceMpeg;
void func_00288F70(struct sceMpeg *);
void func_00288588(struct SceMpegHeap *);
void *func_00288598(void *, u32, s32);
void func_00288DF8(void *, s32, s32);
void func_002892B8(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
void func_00288F70(sceMpeg *arg0) {
    SceMpegSys *in;
    u32 size;

    in = arg0->sys;
    if (D_003F9470 == 0) {
        D_003F8D08 = 1;
        D_003F8D0C = 1;
        D_003F8D88 = 1;
        D_003F8D6C = 3;
        D_003F8D74 = 1;
        D_003F8D2C = 5;
    }
    D_003F8CE8 = (D_003F8CE0 + 15) >> 4;
    D_003F8CEC = (D_003F9470 != 0 && D_003F8D08 == 0) ? ((D_003F8CE4 + 31) >> 5) * 2 : (D_003F8CE4 + 15) >> 4;
    D_003F8CCC = D_003F8CE8 * 16;
    D_003F8CD0 = D_003F8CEC * 16;
    if (D_003F8CCC != arg0->width || D_003F8CD0 != arg0->height) {
        arg0->width = D_003F8CCC;
        arg0->height = D_003F8CD0;
        D_003F8CD4 = D_003F8CCC >> 1;
        D_003F8CD8 = D_003F8CD0 >> 1;
        size = (u32)(D_003F8CCC * 0x180 * D_003F8CD0) >> 8;
        func_00288588((void *)(in + 1));
        in->frameBuf[0] = func_00288598((void *)(in + 1), size, 0x40);
        in->frameBuf[1] = func_00288598((void *)(in + 1), size, 0x40);
        in->frameBuf[2] = func_00288598((void *)(in + 1), size, 0x40);
        func_002892B8(&D_003F8E10, &D_003F8E78, &D_003F8EE0, &D_003F8F48, &D_003F8FB0, &D_003F9018,
                    &D_003F9080, &D_003F90E8, &D_003F9150, in->frameBuf[0], in->frameBuf[1], in->frameBuf[2]);
        func_00288DF8(&D_003F8E10, D_003F8CCC, D_003F8CD0);
        func_00288DF8(&D_003F8E78, D_003F8CCC, D_003F8CD0);
        func_00288DF8(&D_003F8EE0, D_003F8CCC, D_003F8CD0);
        func_00288DF8(&D_003F8F48, D_003F8CCC, D_003F8CD0 / 2);
        func_00288DF8(&D_003F8FB0, D_003F8CCC, D_003F8CD0 / 2);
        func_00288DF8(&D_003F9018, D_003F8CCC, D_003F8CD0 / 2);
        func_00288DF8(&D_003F9080, D_003F8CCC, D_003F8CD0 / 2);
        func_00288DF8(&D_003F90E8, D_003F8CCC, D_003F8CD0 / 2);
        func_00288DF8(&D_003F9150, D_003F8CCC, D_003F8CD0 / 2);
    }
}
