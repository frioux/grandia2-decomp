/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: picture data, reference buffers, time stamps and colour conversion. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

struct SceMpegPicture;

typedef struct {
    volatile s32 count;
    u32 addr;
    u32 size;
    u32 limit;
} Transfer;

extern s32 _pictureData(s32);
extern s32 Second_Field;
extern s32 picture_structure;
extern s32 picture_coding_type;
extern s64 _sceMpegPicPts;
extern s64 _sceMpegPicDts;
extern s32 progressive_sequence;
extern s32 display_horizontal_size;
extern s32 display_vertical_size;
extern s32 top_field_first;
extern s32 repeat_first_field;
extern s32 progressive_frame;
extern s32 frame_center_horizontal_offset[3];
extern s32 frame_center_vertical_offset[3];
extern s32 closed_gop;
extern s32 broken_link;
s32 sprintf(char *, const char *, ...);
extern s32 _sceMpegBitstreamFramenum;
extern s32 _sceMpegPictureDone;
s64 __muldi3(s64, s64);
extern u32 _sceMpegFieldCountTable[16];
void _sceMpegIpuCmd(u32);
s32 _sceMpegDoCallback(sceMpeg *, s32 *);
extern s32 _sceMpegCscError;
extern SceMpegCscState _sceMpegCscState;
/* keep: D_003F9580 */
/* the colour conversion state, seen as another type */
extern Transfer D_003F9580;
extern char D_004001F8[];
s32 AddDmacHandler(s32, void *, s32);
s32 EnableDmac(s32);
s32 DisableDmac(s32);
s32 RemoveDmacHandler(s32, s32);

void _writeFrame(SceMpegPicture *a, s32 framenum);
void _writeFieldPair(SceMpegPicture *a, SceMpegPicture *b, s32 framenum);
void _sceMpegCsc(SceMpegPicture *picture);

s32 _decodePictureData(s32 arg0) {
    s32 result;
    SceMpegPicture *stream;

    if (picture_structure == 3) {
        if (Second_Field != 0) {
            _sceMpegError(STR_00400188);
            Second_Field = 0;
        }
    }
    switch (picture_structure) {
    case 3:
        stream = _sceMpegCurFrame;
        break;
    case 1:
        stream = _sceMpegCurTop;
        break;
    case 2:
        stream = _sceMpegCurBottom;
        break;
    default:
        stream = _sceMpegCurFrame;
        _sceMpegError(STR_004001A8);
        break;
    }
    result = _pictureData(arg0);
    if (result != 0) {
        stream->ref = 1;
    }
    return result;
}

void _frameReorder(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1;
    void *temp_s0;
    temp_s0 = *((void **) (((u8 *) _sceMpegCurMp) + 0x40));
    if (arg1 != 0) {
        if (picture_structure == 3) {
            if (picture_coding_type == 3) {
                var_a0 = _sceMpegAuxFrame;
            } else {
                var_a0 = _sceMpegFwdRefFrame;
            }
            _writeFrame(var_a0, arg0 - 1);
        } else {
            if (picture_coding_type == 3) {
                var_a0_2 = _sceMpegAuxTop;
                var_a1 = _sceMpegAuxBottom;
            } else {
                var_a0_2 = _sceMpegFwdRefTop;
                var_a1 = _sceMpegFwdRefBottom;
            }
            _writeFieldPair(var_a0_2, var_a1, arg0 - 1);
        }
    }
    if ((*((s32 *) (((u8 *) temp_s0) + 0xF8))) == 1) {
        *((s32 *) (((u8 *) temp_s0) + 0xF8)) = 2;
    }
}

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

s32 _sceMpegCheckImageBuf(SceMpegPicture *arg0) {
    char buf[0x100];
    SceMpegSys *m;
    s32 ok;

    m = _sceMpegCurMp->sys;
    if (m->imageHeight != 0) {
        ok = m->imageWidth >= arg0->width && m->imageHeight >= arg0->height;
    } else {
        ok = m->imageSize >= arg0->mbWidth * arg0->mbHeight;
    }
    if (!ok) {
        sprintf(buf, STR_004001C8, arg0->width, arg0->height);
        _sceMpegError(buf);
    }
    return ok;
}

void _sceMpegCopyRaw8(SceMpegPicture *img) {
    SceMpegSys *st;
    u32 src;
    u32 dst;
    u32 d;
    s32 size;
    s32 qwc;
    s32 step;
    s32 passes;
    s32 i;
    s32 j;

    st = _sceMpegCurMp->sys;
    src = img->addr & 0x0FFFFFFF;
    dst = st->imageAddr & 0x0FFFFFFF;
    if (picture_structure == 3 || st->imageHeight == 0) {
        size = img->mbHeight * 0x180;
        qwc = size >> 4;
        if (st->imageHeight != 0) {
            step = (st->imageHeight >> 4) * 0x180;
        } else {
            step = size;
        }
        passes = 1;
    } else {
        step = (st->imageHeight >> 4) * 0xC0;
        size = (img->mbHeight >> 1) * 0x180;
        passes = 2;
        qwc = size >> 4;
    }
    for (j = 0; j < passes; j++) {
        d = dst;
        for (i = 0; i < img->mbWidth; i++) {
            (*(volatile u32 *)(0x1000D480)) = 0;
            (*(volatile u32 *)(0x1000D410)) = src;
            (*(volatile u32 *)(0x1000D420)) = qwc;
            (*(volatile u32 *)(0x1000D400)) = 0x101;
            while ((*(volatile u32 *)(0x1000D400)) & 0x100) {
            }
            (*(volatile u32 *)(0x1000D080)) = 0;
            (*(volatile u32 *)(0x1000D010)) = d;
            (*(volatile u32 *)(0x1000D020)) = qwc;
            (*(volatile u32 *)(0x1000D000)) = 0x100;
            while ((*(volatile u32 *)(0x1000D000)) & 0x100) {
            }
            while ((*(volatile u32 *)(0x1000D020)) != 0) {
            }
            d += step;
            src += size;
        }
        dst += st->imageSize * 0xC0;
    }
}

void _sceMpegSetPictureReady(void) {
    void *temp_a0;
    temp_a0 = *((void **) (((u8 *) _sceMpegCurMp) + 0x40));
    if ((*((s32 *) (((u8 *) temp_a0) + 8))) != 2) {
        *((s32 *) (((u8 *) temp_a0) + 0xAC)) = (s32) _sceMpegBitstreamFramenum;
        *((s32 *) (((u8 *) temp_a0) + 8)) = 2;
    }
    _sceMpegPictureDone = 1;
}

void _sceMpegGetTimeStamp(SceMpegPicture *arg0, s64 *arg1, s64 *arg2, s64 *arg3) {
    SceMpegSys *s;
    s32 s6;
    s32 s0;
    s64 s2;
    s32 s7;
    s32 s1;
    s64 t;

    s = _sceMpegCurMp->sys;
    if (s->ptsGapSet != 0 && arg0->pts < 0 && (s7 = s->lastPts) >= 0) {
        s0 = s->fieldCount;
        s2 = s0 & 1;
        t = __muldi3(s2, s->ptsGap & 1);
        s6 = s->ptsInterpCount;
        s1 = __muldi3(t, s6 & 1);
        *arg1 = s7 + ((s32)(__muldi3(s->ptsGap, s0) >> 1) + s1);
        if (__muldi3(s2, s->ptsGap & 1) != 0) {
            s->ptsInterpCount = s6 + 1;
        }
    } else {
        *arg1 = arg0->pts;
    }
    if (s->nextPtsState == 2 && s->nextPts >= 0) {
        *arg1 = s->nextPts;
        s->nextPtsState = 0;
        s->nextPts = -1;
    }
    *arg2 = arg0->dts;
    *arg3 = ((s64)arg0->progressiveSequence << 8) | ((s64)arg0->progressiveFrame << 7) | ((s64)arg0->topFieldFirst << 6) | ((s64)arg0->repeatFirstField << 5) | ((s64)arg0->pictureStructure << 3) | (s64)arg0->pictureCodingType;
}

void _writeFrame(SceMpegPicture *a, s32 framenum) {
    SceMpegSys *s;

    s = _sceMpegCurMp->sys;
    _sceMpegGetTimeStamp(a, &_sceMpegCurMp->pts, &_sceMpegCurMp->dts, &_sceMpegCurMp->flags);
    s->lastPts = _sceMpegCurMp->pts;
    s->fieldCount = _sceMpegFieldCountTable[(s32)(_sceMpegCurMp->flags >> 5) & 0xF];
    s->displayWidth = a->displayHorizontalSize;
    s->displayHeight = a->displayVerticalSize;
    s->frameCenterOffset[0] = a->frameCenterOffset[0];
    s->frameCenterOffset[1] = a->frameCenterOffset[1];
    s->frameCenterOffset[2] = a->frameCenterOffset[2];
    s->frameCenterOffset[3] = a->frameCenterOffset[3];
    s->frameCenterOffset[4] = a->frameCenterOffset[4];
    s->frameCenterOffset[5] = a->frameCenterOffset[5];
    if (_sceMpegCheckImageBuf(a) == 0) {
        return;
    }
    if (a->ref != 1) {
        return;
    }
    if (s->outputCsc != 0) {
        _sceMpegCsc(a);
    } else {
        _sceMpegCopyRaw8(a);
    }
    _sceMpegSetPictureReady();
}

void _writeFieldPair(SceMpegPicture *a, SceMpegPicture *b, s32 framenum) {
    SceMpegSys *s;
    SceMpegPicture *first, *second;
    s32 flag = 0;

    s = _sceMpegCurMp->sys;
    if (picture_structure == 2) {
        first = a;
        second = b;
        flag = 0x40;
    } else {
        first = b;
        second = a;
    }
    _sceMpegGetTimeStamp(first, &_sceMpegCurMp->pts, &_sceMpegCurMp->dts, &_sceMpegCurMp->flags);
    s->lastPts = _sceMpegCurMp->pts;
    s->fieldCount = 1;
    _sceMpegGetTimeStamp(second, &_sceMpegCurMp->pts2nd, &_sceMpegCurMp->dts2nd, &_sceMpegCurMp->flags2nd);
    s->lastPts = _sceMpegCurMp->pts2nd;
    s->fieldCount = 1;
    s->displayWidth = first->displayHorizontalSize;
    _sceMpegCurMp->flags |= flag;
    _sceMpegCurMp->flags2nd |= flag;
    s->displayHeight = first->displayVerticalSize;
    s->frameCenterOffset[0] = first->frameCenterOffset[0];
    s->frameCenterOffset[1] = second->frameCenterOffset[1];
    s->frameCenterOffset[3] = first->frameCenterOffset[3];
    s->frameCenterOffset[4] = second->frameCenterOffset[4];
    if (_sceMpegCheckImageBuf(a) == 0) {
        return;
    }
    if (a->ref != 1) {
        return;
    }
    if (b->ref != 1) {
        return;
    }
    a->mbHeight *= 2;
    if (s->outputCsc != 0) {
        _sceMpegCsc(a);
    } else {
        _sceMpegCopyRaw8(a);
    }
    a->mbHeight >>= 1;
    _sceMpegSetPictureReady();
}

void _sceMpegCscSingle(u32 addr, s32 qwc) {
    s32 cmd[8];
    s32 n;

    n = qwc << 6;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x1000B010 = addr & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B020 = n;
    *(volatile u32 *)0x1000B000 = 0x100;
    _sceMpegIpuCmd(qwc | 0x70000000);
    cmd[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
}

static inline void ExitHandler(void) {
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}

s32 _sceMpegCscFromHandler(void) {
    *(volatile u32 *)0x1000E010 = 8;
    if (*(volatile u32 *)0x1000B020 != 0 || (*(volatile u32 *)0x1000B000 & 0x100)) {
        _sceMpegCscError = 1;
        return 0;
    }
    if (_sceMpegCscState.done == 0) {
        *(volatile u32 *)0x1000B010 = _sceMpegCscState.dstAddr;
        *(volatile u32 *)0x1000B020 = _sceMpegCscState.qwc;
        *(volatile u32 *)0x1000B000 = 0x100;
        *(volatile u32 *)0x10002000 = _sceMpegCscState.mbs | 0x70000000;
    }
    _sceMpegCscState.done++;
    ExitHandler();
    return 0;
}

void _sceMpegCscMulti(u8 *data, s32 size) {
    s32 new_var;
    s32 rest;
    s32 id;
    s32 event[6];
    rest = size - 0x3FF;
    new_var = 0x3FF;
    D_003F9580.count = (_sceMpegCscError = 0);
    D_003F9580.addr = ((u32) (data + (64 * (16 * (size - new_var))))) & 0xFFFFFFF;
    D_003F9580.size = 0xFFC0;
    D_003F9580.limit = new_var;
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    id = AddDmacHandler(3, _sceMpegCscFromHandler, 0);
    *((volatile u32 *) 0x1000E010) = 8;
    EnableDmac(3);
    *((volatile u32 *) 0x1000B010) = ((u32) data) & 0xFFFFFFF;
    *((volatile u32 *) 0x1000B020) = rest << 6;
    *((volatile u32 *) 0x1000B000) = 0x100;
    *((volatile u32 *) 0x10002000) = (size - new_var) | 0x70000000;
    event[0] = 4;
    _sceMpegDoCallback(_sceMpegCurMp, event);
    while (D_003F9580.count < 2) {
    }
    if (_sceMpegCscError != 0) {
        _sceMpegError(D_004001F8);
    }
    while ((*((volatile s32 *) 0x10002010)) < 0) {
    }
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}

void _sceMpegCsc(SceMpegPicture *picture) {
    s32 cmd[8];
    SceMpegSys *s;
    s32 n;
    u32 src;
    u32 masked;

    n = picture->mbWidth * picture->mbHeight;
    s = *(SceMpegSys *volatile *) &_sceMpegCurMp->sys;
    *(volatile s32 *) cmd = 2;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    _sceMpegIpuCmd(0);
    src = picture->addr;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    masked = src & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B410 = masked;
    *(volatile u32 *)0x1000B420 = n * 0x18;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (n < 0x400) {
        _sceMpegCscSingle(s->imageAddr, n);
    } else {
        _sceMpegCscMulti((u8 *) s->imageAddr, n);
    }
    cmd[0] = 3;
    _sceMpegDoCallback(_sceMpegCurMp, cmd);
}
