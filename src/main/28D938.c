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
extern sceMpeg *_sceMpegCurMp;
extern SceMpegPicture *_sceMpegFwdRefFrame;
extern SceMpegPicture *_sceMpegBwdRefFrame;
extern SceMpegPicture *_sceMpegAuxFrame;
extern SceMpegPicture *_sceMpegFwdRefTop;
extern SceMpegPicture *_sceMpegBwdRefTop;
extern SceMpegPicture *_sceMpegAuxTop;
extern SceMpegPicture *_sceMpegFwdRefBottom;
extern SceMpegPicture *_sceMpegBwdRefBottom;
extern SceMpegPicture *_sceMpegAuxBottom;
extern SceMpegPicture *_sceMpegCurFrame;
extern SceMpegPicture *_sceMpegCurTop;
extern SceMpegPicture *_sceMpegCurBottom;
extern s64 _sceMpegPicPts;
extern s64 _sceMpegPicDts;
extern s32 progressive_sequence;
extern s32 display_horizontal_size;
extern s32 display_vertical_size;
extern s32 picture_coding_type;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 repeat_first_field;
extern s32 progressive_frame;
extern s32 frame_center_horizontal_offset[3];
extern s32 frame_center_vertical_offset[3];
extern s32 closed_gop;
extern s32 broken_link;
s32 _updatePictureBuffers(s32 second) {
    SceMpegSys *m;
    SceMpegPicture *p;
    SceMpegPicture *tmp;
    SceMpegPicture *sel;
    s32 ret;
    s32 lim;
    s32 ps;

    m = _sceMpegCurMp->sys;
    p = ((void *)0);
    ret = 0;
    ps = picture_structure;
    lim = (ps == 3) ? 2 : 4;
    if (picture_coding_type == 3) {
        _sceMpegCurFrame = _sceMpegAuxFrame;
        _sceMpegCurTop = _sceMpegAuxTop;
        _sceMpegCurBottom = _sceMpegAuxBottom;
        if (m->countI + m->countP >= lim) {
            m->unkE8 = 0;
            broken_link = 0;
            closed_gop = 0;
        }
        if ((m->unkE8 != 0 || broken_link != 0) && closed_gop == 0) {
            _sceMpegFwdRefFrame->ref = 0;
            _sceMpegFwdRefTop->ref = 0;
            _sceMpegFwdRefBottom->ref = 0;
        }
        m->unkE8 = 0;
        broken_link = 0;
        if (picture_structure == 3) {
            if (_sceMpegFwdRefFrame->ref == 1 || closed_gop != 0) {
                if (_sceMpegBwdRefFrame->ref == 1) {
                    ret = 1;
                }
            }
        } else {
            if ((_sceMpegFwdRefTop->ref == 1 && _sceMpegFwdRefBottom->ref == 1) || closed_gop != 0) {
                if (_sceMpegBwdRefTop->ref == 1) {
                    if (_sceMpegBwdRefBottom->ref == 1) {
                        ret = 1;
                    }
                }
            }
        }
    } else {
        if (!second) {
            tmp = _sceMpegFwdRefFrame;
            _sceMpegFwdRefFrame = _sceMpegBwdRefFrame;
            _sceMpegBwdRefFrame = tmp;
            tmp = _sceMpegFwdRefTop;
            _sceMpegFwdRefTop = _sceMpegBwdRefTop;
            _sceMpegBwdRefTop = tmp;
            tmp = _sceMpegFwdRefBottom;
            _sceMpegFwdRefBottom = _sceMpegBwdRefBottom;
            _sceMpegBwdRefBottom = tmp;
        }
        _sceMpegCurFrame = _sceMpegBwdRefFrame;
        _sceMpegCurTop = _sceMpegBwdRefTop;
        _sceMpegCurBottom = _sceMpegBwdRefBottom;
        if (picture_structure == 3) {
            if (picture_coding_type != 2 || _sceMpegFwdRefFrame->ref == 1) {
                ret = 1;
            }
        } else {
            sel = (picture_structure == 1) ? _sceMpegBwdRefBottom : _sceMpegBwdRefTop;
            if (picture_coding_type != 2 || (second && sel->ref == 1)
                || (_sceMpegFwdRefTop->ref == 1 && _sceMpegFwdRefBottom->ref == 1)) {
                ret = 1;
            }
        }
    }
    switch (picture_structure) {
    case 3:
        p = _sceMpegCurFrame;
        break;
    case 1:
        p = _sceMpegCurTop;
        break;
    case 2:
        p = _sceMpegCurBottom;
        break;
    }
    p->pts = _sceMpegPicPts;
    p->dts = _sceMpegPicDts;
    p->pictureCodingType = picture_coding_type;
    p->pictureStructure = picture_structure;
    p->progressiveSequence = progressive_sequence;
    p->progressiveFrame = progressive_frame;
    p->topFieldFirst = top_field_first;
    p->repeatFirstField = repeat_first_field;
    p->ref = 0;
    p->frameCenterOffset[0] = frame_center_horizontal_offset[0];
    p->frameCenterOffset[1] = frame_center_horizontal_offset[1];
    p->frameCenterOffset[2] = frame_center_horizontal_offset[2];
    p->frameCenterOffset[3] = frame_center_vertical_offset[0];
    p->frameCenterOffset[4] = frame_center_vertical_offset[1];
    p->frameCenterOffset[5] = frame_center_vertical_offset[2];
    p->displayHorizontalSize = display_horizontal_size;
    p->displayVerticalSize = display_vertical_size;
    return ret;
}
