/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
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
extern s64 _sceMpegPicPts;
extern s64 _sceMpegPicDts;
extern s32 picture_coding_type;
struct sceMpeg;
u32 _getBits(s32);
s32 _getHeader(void);
void _groupOfPicturesHeader(void);
void _nextStartCode(void);
void _pictureHeader(void);
void _sequenceHeader(void);
typedef struct {
    s32 mode;
    s64 a;
    s64 b;
} Req;
s32 _sceMpegDoCallback(sceMpeg *, Req *);
s32 _getHeader(void) {
    Req r;

    for (;;) {
        _nextStartCode();
        switch (_getBits(32)) {
        case 0x1B3:
            _sequenceHeader();
            break;
        case 0x1B8:
            _groupOfPicturesHeader();
            break;
        case 0x100:
            _pictureHeader();
            r.mode = 5;
            r.a = -1;
            r.b = -1;
            _sceMpegDoCallback(_sceMpegCurMp, &r);
            _sceMpegPicPts = r.a;
            _sceMpegPicDts = r.b;
            return picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}
