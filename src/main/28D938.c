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
extern sceMpeg *D_003F8B9C;
extern SceMpegPicture *D_003F8BC0;
extern SceMpegPicture *D_003F8BC4;
extern SceMpegPicture *D_003F8BC8;
extern SceMpegPicture *D_003F8BCC;
extern SceMpegPicture *D_003F8BD0;
extern SceMpegPicture *D_003F8BD4;
extern SceMpegPicture *D_003F8BD8;
extern SceMpegPicture *D_003F8BDC;
extern SceMpegPicture *D_003F8BE0;
extern SceMpegPicture *D_003F8E04;
extern SceMpegPicture *D_003F8E08;
extern SceMpegPicture *D_003F8E0C;
extern s64 D_003F9448;
extern s64 D_003F9450;
extern s32 D_003F8D08;
extern s32 D_003F8D30;
extern s32 D_003F8D34;
extern s32 D_003F8D3C;
extern s32 D_003F8D6C;
extern s32 D_003F8D70;
extern s32 D_003F8D80;
extern s32 D_003F8D88;
extern s32 D_003F8DA8[3];
extern s32 D_003F8DB8[3];
extern s32 D_003F8DF0;
extern s32 D_003F8DF4;
s32 func_0028D938(s32 second) {
    SceMpegSys *m;
    SceMpegPicture *p;
    SceMpegPicture *tmp;
    SceMpegPicture *sel;
    s32 ret;
    s32 lim;
    s32 ps;

    m = D_003F8B9C->sys;
    p = ((void *)0);
    ret = 0;
    ps = D_003F8D6C;
    lim = (ps == 3) ? 2 : 4;
    if (D_003F8D3C == 3) {
        D_003F8E04 = D_003F8BC8;
        D_003F8E08 = D_003F8BD4;
        D_003F8E0C = D_003F8BE0;
        if (m->countI + m->countP >= lim) {
            m->unkE8 = 0;
            D_003F8DF4 = 0;
            D_003F8DF0 = 0;
        }
        if ((m->unkE8 != 0 || D_003F8DF4 != 0) && D_003F8DF0 == 0) {
            D_003F8BC0->ref = 0;
            D_003F8BCC->ref = 0;
            D_003F8BD8->ref = 0;
        }
        m->unkE8 = 0;
        D_003F8DF4 = 0;
        if (D_003F8D6C == 3) {
            if (D_003F8BC0->ref == 1 || D_003F8DF0 != 0) {
                if (D_003F8BC4->ref == 1) {
                    ret = 1;
                }
            }
        } else {
            if ((D_003F8BCC->ref == 1 && D_003F8BD8->ref == 1) || D_003F8DF0 != 0) {
                if (D_003F8BD0->ref == 1) {
                    if (D_003F8BDC->ref == 1) {
                        ret = 1;
                    }
                }
            }
        }
    } else {
        if (!second) {
            tmp = D_003F8BC0;
            D_003F8BC0 = D_003F8BC4;
            D_003F8BC4 = tmp;
            tmp = D_003F8BCC;
            D_003F8BCC = D_003F8BD0;
            D_003F8BD0 = tmp;
            tmp = D_003F8BD8;
            D_003F8BD8 = D_003F8BDC;
            D_003F8BDC = tmp;
        }
        D_003F8E04 = D_003F8BC4;
        D_003F8E08 = D_003F8BD0;
        D_003F8E0C = D_003F8BDC;
        if (D_003F8D6C == 3) {
            if (D_003F8D3C != 2 || D_003F8BC0->ref == 1) {
                ret = 1;
            }
        } else {
            sel = (D_003F8D6C == 1) ? D_003F8BDC : D_003F8BD0;
            if (D_003F8D3C != 2 || (second && sel->ref == 1)
                || (D_003F8BCC->ref == 1 && D_003F8BD8->ref == 1)) {
                ret = 1;
            }
        }
    }
    switch (D_003F8D6C) {
    case 3:
        p = D_003F8E04;
        break;
    case 1:
        p = D_003F8E08;
        break;
    case 2:
        p = D_003F8E0C;
        break;
    }
    p->pts = D_003F9448;
    p->dts = D_003F9450;
    p->pictureCodingType = D_003F8D3C;
    p->pictureStructure = D_003F8D6C;
    p->progressiveSequence = D_003F8D08;
    p->progressiveFrame = D_003F8D88;
    p->topFieldFirst = D_003F8D70;
    p->repeatFirstField = D_003F8D80;
    p->ref = 0;
    p->frameCenterOffset[0] = D_003F8DA8[0];
    p->frameCenterOffset[1] = D_003F8DA8[1];
    p->frameCenterOffset[2] = D_003F8DA8[2];
    p->frameCenterOffset[3] = D_003F8DB8[0];
    p->frameCenterOffset[4] = D_003F8DB8[1];
    p->frameCenterOffset[5] = D_003F8DB8[2];
    p->displayHorizontalSize = D_003F8D30;
    p->displayVerticalSize = D_003F8D34;
    return ret;
}
