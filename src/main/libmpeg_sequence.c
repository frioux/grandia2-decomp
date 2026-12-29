/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: the sequence header and its extensions, quantiser matrices, the default DMA callbacks. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

struct SceMpegHeap;

struct SceMpegPicture;

typedef struct {
    u8 b[0x180];
} Row;

typedef struct {
    s32 type;
    u8 unk4[0x1C];
} SceMpegCbData;

void _extensionAndUserData(void);
void _sceMpegIpuCmd(u32);
void _sceMpegIpuWait(void);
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
extern s32 mb_width;
extern s32 mb_height;
extern s32 progressive_sequence;
extern s32 chroma_format;
extern s32 matrix_coefficients;
extern s32 picture_structure;
extern s32 frame_pred_frame_dct;
extern s32 progressive_frame;
extern s32 MPEG2_Flag;
void _sceMpegHeapRelease(struct SceMpegHeap *);
void *_sceMpegHeapAlloc(void *, u32, s32);
void _sceMpegSetPicBufSize(void *, s32, s32);
void _sceMpegDoCallback(s32 *, SceMpegCbData *);
extern s32 profile_and_level_indication;
extern s32 low_delay;
extern s32 frame_rate_extension_n;
extern s32 frame_rate_extension_d;
void _sceMpegSetIpuMp1(s32);
extern s32 video_format;
extern s32 color_description;
extern s32 color_primaries;
extern s32 transfer_characteristics;
extern s32 display_horizontal_size;
extern s32 display_vertical_size;
extern char D_003FFEA8[];
extern char D_003FFED8[];
extern char D_003FFEF0[];
extern char D_003FFF28[];
void sceIpuStopDMA(void *);
void sceIpuRestartDMA(void *);

void _initializeSequence(sceMpeg *arg0);
void _sceMpegLoadDefaultQm(u32 cmd, u32 addr);
void _sceMpegSetPicBufAddr(u32 *a0, u32 *a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5, u32 *a6, u32 *a7, u32 *a8, Row *y, Row *u, Row *v);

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
        _sceMpegError(STR_003FFE48);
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

static inline u32 unc(void *p) { return (((u32)(p) & 0x0FFFFFFF) | 0x20000000); }

void _sceMpegSetPicBufAddr(u32 *a0, u32 *a1, u32 *a2, u32 *a3, u32 *a4, u32 *a5, u32 *a6, u32 *a7, u32 *a8, Row *y, Row *u, Row *v) {
    s32 ym;
    s32 n;

    ym = (u32)y & 0x0FFFFFFF;
    n = Coded_Picture_Width * Coded_Picture_Height / 512;
    *a0 = (((u32)(y) & 0x0FFFFFFF) | 0x20000000);
    *a1 = (((u32)(u) & 0x0FFFFFFF) | 0x20000000);
    *a2 = (((u32)(v) & 0x0FFFFFFF) | 0x20000000);
    *a3 = ym | 0x20000000;
    *a4 = (((u32)(u) & 0x0FFFFFFF) | 0x20000000);
    *a5 = (((u32)(v) & 0x0FFFFFFF) | 0x20000000);
    *a6 = unc(y + n);
    *a7 = unc(u + n);
    *a8 = unc(v + n);
}

void _sceMpegLoadDefaultQm(u32 cmd, u32 addr) {
    SceMpegCbData data;

    data.type = 2;
    _sceMpegDoCallback(_sceMpegCurMp, &data);
    _sceMpegIpuWait();
    *(volatile u32 *)0x10002000 = 0;
    _sceMpegIpuWait();
    *(volatile u32 *)0x1000B410 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    _sceMpegIpuCmd(cmd);
    _sceMpegIpuWait();
    data.type = 3;
    _sceMpegDoCallback(_sceMpegCurMp, &data);
}

void _sequenceExtension(void) {
    u32 v;
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    MPEG2_Flag = 1;
    _sceMpegSetIpuMp1(0);
    v = _getBits(0x1C);
    a = (v >> 1) & 0xFFF;
    b = (v >> 13) & 3;
    c = (v >> 15) & 3;
    chroma_format = (v >> 17) & 3;
    if (chroma_format != 1) {
        _sceMpegError(STR_003FFE60);
    }
    progressive_sequence = (v >> 19) & 1;
    profile_and_level_indication = v >> 20;
    v = _getBits(0x10);
    frame_rate_extension_d = v & 0x1F;
    frame_rate_extension_n = (v >> 5) & 3;
    low_delay = (v >> 7) & 1;
    d = v >> 8;
    if (profile_and_level_indication != 0x48 && profile_and_level_indication != 0x58) {
        _sceMpegError(STR_003FFE88);
    }
    horizontal_size = (c << 12) | (horizontal_size & 0xFFF);
    vertical_size = (b << 12) | (vertical_size & 0xFFF);
    bit_rate_value += a << 18;
    vbv_buffer_size += d << 10;
}

void _sequenceDisplayExtension(void) {
    s32 *p;
    s32 *q;

    p = &video_format;
    q = &color_description;
    *p = _getBits(3);
    if ((*q = _getBits(1)) != 0) {
        p = &color_primaries;
        *p = _getBits(8);
        q = &transfer_characteristics;
        *q = _getBits(8);
        p = &matrix_coefficients;
        *p = _getBits(8);
    }
    p = &display_horizontal_size;
    *p = _getBits(0xE);
    q = &display_vertical_size;
    _getBits(1);
    *q = _getBits(0xE);
}

void _sequenceScalableExtension(void) {
    _sceMpegError(D_003FFEA8);
}

void _unknownExtension(void) {
    _sceMpegError(D_003FFED8);
}

void _pictureSpatialScalableExtension(void) {
    _sceMpegError(D_003FFEF0);
}

void _pictureTemporalScalableExtension(void) {
    _sceMpegError(D_003FFF28);
}

void _sceMpegDefaultStopDMA(sceMpeg *mp) {
    sceIpuStopDMA(&mp->sys->ipuDmaEnv);
}

void _sceMpegDefaultRestartDMA(sceMpeg *mp) {
    sceIpuRestartDMA(&mp->sys->ipuDmaEnv);
}
