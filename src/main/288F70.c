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
extern SceMpegPicture _sceMpegPicFrame0;
extern SceMpegPicture _sceMpegPicFrame1;
extern SceMpegPicture _sceMpegPicFrame2;
extern SceMpegPicture _sceMpegPicTop0;
extern SceMpegPicture _sceMpegPicTop1;
extern SceMpegPicture _sceMpegPicTop2;
extern SceMpegPicture _sceMpegPicBottom0;
extern SceMpegPicture _sceMpegPicBottom1;
extern SceMpegPicture _sceMpegPicBottom2;
extern s32 Coded_Picture_Width;
extern s32 Coded_Picture_Height;
extern s32 Chroma_Width;
extern s32 Chroma_Height;
extern s32 horizontal_size;
extern s32 vertical_size;
extern s32 mb_width;
extern s32 mb_height;
extern s32 progressive_sequence;
extern s32 chroma_format;
extern s32 matrix_coefficients;
extern s32 picture_structure;
extern s32 frame_pred_frame_dct;
extern s32 progressive_frame;
extern s32 MPEG2_Flag;
struct SceMpegHeap;
struct SceMpegPicture;
struct sceMpeg;
void _initializeSequence(struct sceMpeg *);
void _sceMpegHeapRelease(struct SceMpegHeap *);
void *_sceMpegHeapAlloc(void *, u32, s32);
void _sceMpegSetPicBufSize(void *, s32, s32);
void _sceMpegSetPicBufAddr(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
void _initializeSequence(sceMpeg *arg0) {
    SceMpegSys *in;
    u32 size;

    in = arg0->sys;
    if (MPEG2_Flag == 0) {
        progressive_sequence = 1;
        chroma_format = 1;
        progressive_frame = 1;
        picture_structure = 3;
        frame_pred_frame_dct = 1;
        matrix_coefficients = 5;
    }
    mb_width = (horizontal_size + 15) >> 4;
    mb_height = (MPEG2_Flag != 0 && progressive_sequence == 0) ? ((vertical_size + 31) >> 5) * 2 : (vertical_size + 15) >> 4;
    Coded_Picture_Width = mb_width * 16;
    Coded_Picture_Height = mb_height * 16;
    if (Coded_Picture_Width != arg0->width || Coded_Picture_Height != arg0->height) {
        arg0->width = Coded_Picture_Width;
        arg0->height = Coded_Picture_Height;
        Chroma_Width = Coded_Picture_Width >> 1;
        Chroma_Height = Coded_Picture_Height >> 1;
        size = (u32)(Coded_Picture_Width * 0x180 * Coded_Picture_Height) >> 8;
        _sceMpegHeapRelease((void *)(in + 1));
        in->frameBuf[0] = _sceMpegHeapAlloc((void *)(in + 1), size, 0x40);
        in->frameBuf[1] = _sceMpegHeapAlloc((void *)(in + 1), size, 0x40);
        in->frameBuf[2] = _sceMpegHeapAlloc((void *)(in + 1), size, 0x40);
        _sceMpegSetPicBufAddr(&_sceMpegPicFrame0, &_sceMpegPicFrame1, &_sceMpegPicFrame2, &_sceMpegPicTop0, &_sceMpegPicTop1, &_sceMpegPicTop2,
                    &_sceMpegPicBottom0, &_sceMpegPicBottom1, &_sceMpegPicBottom2, in->frameBuf[0], in->frameBuf[1], in->frameBuf[2]);
        _sceMpegSetPicBufSize(&_sceMpegPicFrame0, Coded_Picture_Width, Coded_Picture_Height);
        _sceMpegSetPicBufSize(&_sceMpegPicFrame1, Coded_Picture_Width, Coded_Picture_Height);
        _sceMpegSetPicBufSize(&_sceMpegPicFrame2, Coded_Picture_Width, Coded_Picture_Height);
        _sceMpegSetPicBufSize(&_sceMpegPicTop0, Coded_Picture_Width, Coded_Picture_Height / 2);
        _sceMpegSetPicBufSize(&_sceMpegPicTop1, Coded_Picture_Width, Coded_Picture_Height / 2);
        _sceMpegSetPicBufSize(&_sceMpegPicTop2, Coded_Picture_Width, Coded_Picture_Height / 2);
        _sceMpegSetPicBufSize(&_sceMpegPicBottom0, Coded_Picture_Width, Coded_Picture_Height / 2);
        _sceMpegSetPicBufSize(&_sceMpegPicBottom1, Coded_Picture_Width, Coded_Picture_Height / 2);
        _sceMpegSetPicBufSize(&_sceMpegPicBottom2, Coded_Picture_Width, Coded_Picture_Height / 2);
    }
}
