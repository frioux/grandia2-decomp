/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
/* score 160 */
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
extern s32 D_003F8D58[2][2];
extern s32 D_003F8D68;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 frame_pred_frame_dct;
extern s32 D_003F8D78;
extern s32 D_003F8D7C;
extern s32 repeat_first_field;
extern s32 D_003F8D84;
extern s32 progressive_frame;
extern s32 D_003F8D8C;
extern s32 D_003F8D90;
extern s32 D_003F8D94;
extern s32 D_003F8D98;
extern s32 D_003F8D9C;
extern s32 D_003F8DA0;
extern s32 D_003F9474;
extern s32 D_003F9478;
struct sceMpeg;
u32 _getBits(s32);
void func_0028D120(void);
void func_0028D120(void) {
    SceMpegSys *p;

    p = _sceMpegCurMp->sys;
    D_003F8D58[0][0] = _getBits(4);
    D_003F8D58[0][1] = _getBits(4);
    D_003F8D58[1][0] = _getBits(4);
    D_003F8D58[1][1] = _getBits(4);
    D_003F8D68 = _getBits(2);
    (*(volatile u32 *)0x10002010) = ((*(volatile u32 *)0x10002010) & 0xFFFCFFFF) | (D_003F8D68 << 16);
    picture_structure = _getBits(2);
    if (p->firstFieldStructure == 0) {
        p->firstFieldStructure = picture_structure;
    }
    top_field_first = _getBits(1);
    frame_pred_frame_dct = _getBits(1);
    D_003F8D78 = _getBits(1);
    D_003F9474 = _getBits(1);
    (*(volatile u32 *)0x10002010) = ((*(volatile u32 *)0x10002010) & 0xFFBFFFFF) | (D_003F9474 << 22);
    D_003F8D7C = _getBits(1);
    (*(volatile u32 *)0x10002010) = ((*(volatile u32 *)0x10002010) & 0xFFDFFFFF) | (D_003F8D7C << 21);
    D_003F9478 = _getBits(1);
    (*(volatile u32 *)0x10002010) = ((*(volatile u32 *)0x10002010) & 0xFFEFFFFF) | (D_003F9478 << 20);
    repeat_first_field = _getBits(1);
    D_003F8D84 = _getBits(1);
    progressive_frame = _getBits(1);
    D_003F8D8C = _getBits(1);
    if (D_003F8D8C != 0) {
        D_003F8D90 = _getBits(1);
        D_003F8D94 = _getBits(3);
        D_003F8D98 = _getBits(1);
        D_003F8D9C = _getBits(7);
        D_003F8DA0 = _getBits(8);
    }
}
