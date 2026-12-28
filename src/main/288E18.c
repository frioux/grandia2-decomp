/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

struct sceMpeg;
void _extensionAndUserData(void);
u32 _getBits(s32);
void _initializeSequence(struct sceMpeg *);
void _sceMpegError(s32);
void _sceMpegIpuCmd(u32);
void _sceMpegIpuWait(void);
void _sceMpegLoadDefaultQm(s32, s32);
void _sequenceHeader(void);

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
extern u8 _sceMpegDefNonIntraQuantMatrix[64];
extern u8 default_intra_quantizer_matrix[64];
extern s32 horizontal_size;
extern s32 vertical_size;
extern s32 aspect_ratio_information;
extern s32 frame_rate_code;
extern s32 bit_rate_value;
extern s32 vbv_buffer_size;
extern s32 constrained_parameters_flag;
extern s32 load_intra_quantizer_matrix;
extern s32 load_non_intra_quantizer_matrix;
extern char _sceMpegVerticalSizeStr[];
void _sequenceHeader(void) {
    u32 v;
    s32 t;
    u32 *p;

    _sceMpegCurMp->sys->firstFieldStructure = 0;
    v = _getBits(0x20);
    frame_rate_code = v & 0xF;
    aspect_ratio_information = (v >> 4) & 0xF;
    t = (v >> 8) & 0xFFF;
    vertical_size = t;
    horizontal_size = v >> 20;
    if (t > 0xAF0) {
        _sceMpegError(_sceMpegVerticalSizeStr);
    }
    v = _getBits(0x1E);
    constrained_parameters_flag = v & 1;
    vbv_buffer_size = (v >> 1) & 0x3FF;
    bit_rate_value = v >> 12;
    p = &load_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x50000000);
        _sceMpegIpuWait();
    } else {
        _sceMpegLoadDefaultQm(0x50000000, default_intra_quantizer_matrix);
    }
    p = &load_non_intra_quantizer_matrix;
    if ((*p = _getBits(1)) != 0) {
        _sceMpegIpuWait();
        _sceMpegIpuCmd(0x58000000);
        _sceMpegIpuWait();
    } else {
        _sceMpegLoadDefaultQm(0x58000000, _sceMpegDefNonIntraQuantMatrix);
    }
    _extensionAndUserData();
    _initializeSequence(_sceMpegCurMp);
}
