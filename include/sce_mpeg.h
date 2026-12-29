/* Sony's libmpeg structures. */
#ifndef SCE_MPEG_H
#define SCE_MPEG_H

#include "common.h"

/* What a stream callback is given. */
typedef enum { SCE_MPEG_CB_0 } SceMpegCbType;
typedef struct {
    SceMpegCbType type;
    SceMpegCbType header;
    SceMpegCbType data;
    SceMpegCbType len;
    u64 pts;
    u64 dts;
} SceMpegCbDataStr;

typedef s32 (*SceMpegCbFunc)(void *mp, void *cbdata, void *anyData);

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

typedef struct SceMpegStrType {
    u64 pattern;
    u64 mask;
} SceMpegStrType;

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

typedef struct SceMpegPredArg {
    u8 data[0x1C];
} SceMpegPredArg;

typedef struct SceMpegMbSlot {
    u8 *predBuf;
    u32 blockBuf;
    u8 *predSrcA[4];
    u8 *predSrcB[4];
    void (*predFuncA[4])(void *);
    void (*predFuncB[4])(void *);
    SceMpegPredArg predArgA[4];
    SceMpegPredArg predArgB[4];
    u8 *dst;
    s32 predCount;
    s32 intra;
    s32 dctType;
    s32 predPending;
    s32 skipped;
} SceMpegMbSlot;

typedef struct SceMpegMbSlots {
    SceMpegMbSlot slot[2];
    s32 cur;
    s32 unk284;
} SceMpegMbSlots;

/* The IPU and its two DMA channels, saved while a callback borrows them. */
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

/* A decoder's private state, in the work area sceMpegCreate is given. */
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

/* A decoder: what the caller of sceMpeg sees. */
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

typedef struct SceMpegHeap {
    u32 base;
    u32 size;
    u32 cur;
    u32 mark;
} SceMpegHeap;

/* The colour conversion in progress. */
typedef struct {
    volatile s32 done;
    u32 dstAddr;
    u32 qwc;
    u32 mbs;
} SceMpegCscState;

/* The demultiplexer's bit stream. */
typedef struct {
    u64 buf;
    s32 pad8;
    u8 *ptr;
    u32 bits;
    s32 pad14;
    s64 total;
    u8 *start;
    u8 *end;
    s32 size;
} SceMpegBs;

/* The decoder whose picture is being decoded, and the pictures it decodes between. */
extern sceMpeg *_sceMpegCurMp;
extern SceMpegPicture *_sceMpegFwdRefFrame;
extern SceMpegPicture *_sceMpegFwdRefTop;
extern SceMpegPicture *_sceMpegFwdRefBottom;
extern SceMpegPicture *_sceMpegBwdRefFrame;
extern SceMpegPicture *_sceMpegBwdRefTop;
extern SceMpegPicture *_sceMpegBwdRefBottom;
extern SceMpegPicture *_sceMpegAuxFrame;
extern SceMpegPicture *_sceMpegAuxTop;
extern SceMpegPicture *_sceMpegAuxBottom;
extern SceMpegPicture *_sceMpegCurFrame;
extern SceMpegPicture *_sceMpegCurTop;
extern SceMpegPicture *_sceMpegCurBottom;

void _sceMpegError();
void _sceMpegErrorf(char *fmt, s32 arg);
s32 _sceMpegDecodeNextPicture();
s32 _getHeader(void);
u32 _showBits(s32 n);
void _flushBuffer(u32 n);
s32 _sceMpegIpuVdec(s32 table);

#endif
