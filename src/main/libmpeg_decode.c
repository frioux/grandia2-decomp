/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: decoding the next picture, field pictures, and the IPU's restart and errors. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

#define REG(a) (*(volatile u32 *)(a))

typedef struct {
    s32 a;
    s32 b;
} Arg;

typedef struct {
    u64 tag;
    u64 pad;
} __attribute__((aligned(8))) Tag;

extern s32 _sceMpegPictureDone;
extern s32 picture_structure;
s32 _decodePictureData(s32, s32);
void _frameReorder(s32, s32);
void _sceMpegCallNodata(s32);
s32 _updatePictureBuffers(s32);
extern s32 _sceMpegBitstreamFramenum;
extern s32 Second_Field;
extern s32 MPEG2_Flag;
void _sceMpegSetIpuMp1(s32);
void _writeFrame(SceMpegPicture *a, s32 framenum);
void _writeFieldPair(SceMpegPicture *a, SceMpegPicture *b, s32 framenum);
extern u8 *_sceMpegSprWork;
extern SceMpegMbSlots _sceMpegMbSlots;
extern s32 _sceMpegDcReset;
extern s32 _sceMpegBitsStale;
u32 sceIpuSync(s32, s32);
extern void printf(s32 *, s32);
extern void sprintf(void *, s32, s32);
void _sceMpegDoCallback(sceMpeg *, Arg *);
extern Tag _sceMpegIpuToTags[];

s32 _decodePicture(sceMpeg *mp, s32 count, s32 mode);
s32 _decodeFramePicture(sceMpeg *arg0, s32 arg1, s32 arg2);
s32 _sceMpegOutputLastFrame(void *arg0);
s32 _decodeFieldPictures(sceMpeg *arg0, s32 arg1, s32 arg2);
void _outputLastFrameOfSequence(s32 arg0);

s32 _sceMpegHeapRemain(void *arg0) {
    return (*(s32 *)((u8 *)(arg0) + 0) + *(s32 *)((u8 *)(arg0) + 4)) - *(s32 *)((u8 *)(arg0) + 8);
}

s32 _sceMpegDecodeNextPicture(sceMpeg *mp) {
    SceMpegSys *s;
    u32 code;
    s32 r;

    code = 1;
    r = 0;
    s = mp->sys;
    s->isEnd = 0;
    if (s->imageAddr & 0x3F) {
        _sceMpegErrorf(STR_003FFDB8, s->imageAddr);
        return -1;
    }
    _sceMpegPictureDone = 0;
    do {
        if (r != -1) {
            do {
                code = _getHeader();
            } while (code != 0 && picture_structure != s->firstFieldStructure);
        }
        switch (code) {
        case 0:
            _sceMpegOutputLastFrame(mp);
            s->isEnd = 1;
            break;
        case 1:
            s->countB = 0;
            s->countP = 0;
            s->countI = 0;
            r = _decodePicture(mp, 0, s->decodeModeI);
            s->countI++;
            break;
        case 2:
            r = _decodePicture(mp, s->countP, s->decodeModeP);
            s->countP++;
            break;
        case 3:
        case 4:
            r = _decodePicture(mp, s->countB, s->decodeModeB);
            s->countB++;
            break;
        }
    } while (_sceMpegPictureDone == 0);
    return 1;
}

s32 _decodeFramePicture(sceMpeg *arg0, s32 arg1, s32 arg2) {
    s32 ret;
    s32 flag;
    s32 t;
    s32 r;
    SceMpegSys *sub;

    flag = 0;
    sub = arg0->sys;
    if (!(arg2 != -1 && arg1 >= arg2)) {
        if (sub->outputState == 0) {
            arg0->frameCount = 0;
            sub->outputState = 1;
        }
        r = _updatePictureBuffers(0); t = 0; if (r != 0) t = _decodePictureData(_sceMpegBitstreamFramenum, sub->sequenceFramenum) != 0; ret = t;
    } else {
        ret = _updatePictureBuffers(0);
        _sceMpegCallNodata(arg0);
        flag = 1;
    }
    _frameReorder(_sceMpegBitstreamFramenum, sub->sequenceFramenum);
    if (picture_structure != 3 && flag == 0) {
        Second_Field = Second_Field == 0;
    }
    arg0->frameCount = _sceMpegBitstreamFramenum - sub->readyFramenum;
    if (Second_Field == 0) {
        _sceMpegBitstreamFramenum++;
        sub->sequenceFramenum++;
    }
    return ret;
}

s32 _decodePicture(sceMpeg *mp, s32 count, s32 mode) {
    if (picture_structure != 3) {
        return _decodeFieldPictures(mp, count, mode);
    }
    return _decodeFramePicture(mp, count, mode);
}

s32 _decodeFieldPictures(sceMpeg *arg0, s32 arg1, s32 arg2) {
    s32 flag;
    s32 ret;
    s32 t;
    s32 t2;
    SceMpegSys *st;

    flag = 0;
    st = arg0->sys;
    Second_Field = 0;
    if (arg2 == -1 || arg1 < arg2) {
        flag = 1;
    }
    if (st->outputState == 0) {
        arg0->frameCount = 0;
        st->outputState = 1;
    }
    if (_updatePictureBuffers(0) != 0 && flag != 0) {
        _decodePictureData(_sceMpegBitstreamFramenum, st->sequenceFramenum);
    }
    Second_Field = 1;
    if (_getHeader() == 0) {
        _sceMpegOutputLastFrame(arg0);
        st->isEnd = 1;
        return 0;
    }
    t = (st->firstFieldStructure != 1) ? 1 : 2;
    if (picture_structure != t) {
        return -1;
    }
    ret = 0;
    t2 = 0;
    if (_updatePictureBuffers(1) != 0) {
        t2 = 1;
    }
    if (t2 != 0 && flag != 0) {
        if (_decodePictureData(_sceMpegBitstreamFramenum, st->sequenceFramenum) != 0) {
            ret = 1;
        }
    }
    _frameReorder(_sceMpegBitstreamFramenum, st->sequenceFramenum);
    Second_Field = 0;
    arg0->frameCount = _sceMpegBitstreamFramenum - st->readyFramenum;
    _sceMpegBitstreamFramenum++;
    st->sequenceFramenum++;
    if (flag == 0) {
        _sceMpegCallNodata(arg0);
    }
    return ret;
}

s32 _sceMpegOutputLastFrame(void *arg0) {
    s32 var_a0;
    void *temp_s1;

    temp_s1 = *(void **)((u8 *)(arg0) + 0x40);
    var_a0 = 0;
    if ((*(s32 *)((u8 *)(temp_s1) + 4) != 0) && (*(s32 *)((u8 *)(temp_s1) + 8) != 0)) {
        _outputLastFrameOfSequence(_sceMpegBitstreamFramenum);
        var_a0 = 1;
        *(s32 *)((u8 *)(arg0) + 8) = (s32) (_sceMpegBitstreamFramenum - *(s32 *)((u8 *)(temp_s1) + 0xAC));
        *(s32 *)((u8 *)(temp_s1) + 4) = 0;
    }
    return var_a0;
}

void _sceMpegResetMpeg2Flag(void) {
    MPEG2_Flag = 0;
    _sceMpegSetIpuMp1(1);
}

void _outputLastFrameOfSequence(s32 arg0) {
    if (Second_Field != 0) {
        _sceMpegError(STR_003FFE18, arg0);
    } else if (picture_structure == 3) {
        _writeFrame(_sceMpegBwdRefFrame, arg0 - 1);
    } else {
        _writeFieldPair(_sceMpegBwdRefTop, _sceMpegBwdRefBottom, arg0 - 1);
    }
    Second_Field = 0;
}

void _sceMpegInitMbBuf(void) {
    _sceMpegSetIpuMp1(1);
    _sceMpegMbSlots.slot[0].predBuf = _sceMpegSprWork;
    _sceMpegMbSlots.slot[0].blockBuf = (u32)(_sceMpegSprWork + 0x1800);
    _sceMpegMbSlots.slot[1].predBuf = _sceMpegSprWork + 0x1B00;
    _sceMpegMbSlots.slot[1].blockBuf = (u32)(_sceMpegSprWork + 0x3300);
    _sceMpegMbSlots.cur = 0;
}

static inline void DIntr(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

static inline void EIntr(void) {
    __asm__ volatile("ei");
}

void _sceMpegResetIpu(void) {
    _sceMpegDcReset = 0;
    _sceMpegBitsStale = 1;
    DIntr();
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B000) = 0;
    REG(0x1000B400) = 0;
    REG(0x1000D400) = 0;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    EIntr();
    REG(0x1000B020) = 0;
    REG(0x1000B420) = 0;
    REG(0x1000D420) = 0;
    REG(0x10002010) = 0x40000000;
    sceIpuSync(0, 0);
}

void _sceMpegPrintError(s32 arg0) {
    printf(STR_003FFE38, arg0);
}

void _sceMpegErrorf(char *fmt, s32 arg) {
    u8 sp[256];
    sprintf(sp, fmt, arg);
    _sceMpegError(sp);
}

void _sceMpegError(char *msg) {
    Arg s;
    if (_sceMpegCurMp != ((void *)0) && _sceMpegCurMp->sys != ((void *)0) && _sceMpegCurMp->sys->callbacks[0].func != 0) {
        s.b = (s32)msg;
        s.a = 0;
        _sceMpegDoCallback(_sceMpegCurMp, &s);
    } else {
        _sceMpegPrintError((s32)msg);
    }
}

/* Sends the bit stream to the IPU through a chain of DMA tags. */
void _sceMpegSendBsChain(u32 addr, s32 size) {
    Tag *tag;
    s32 n;
    s32 id;
    u32 hi;

    tag = (Tag *)(((u32)_sceMpegIpuToTags & 0x0FFFFFFF) | 0x20000000);
    while (size > 0) {
        n = (size > 0xFFF40) ? 0xFFF40 : size;
        hi = addr & 0x0FFFFFFF;
        id = 0;
        size -= n;
        if (size != 0) {
            id = 3;
        }
        tag->tag = ((u64)hi << 32) | ((u64)id << 28) | (u32)((n + 15) / 16);
        addr += n;
        tag++;
    }
    *(volatile u32 *)0x1000B430 = (u32)_sceMpegIpuToTags & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B400 = 0x105;
}

s32 _sceMpegSetPicBufSize(void *arg0, s32 arg1, s32 arg2) {
    *((s32 *) (((u8 *) arg0) + 4)) = arg1;
    *((s32 *) (((u8 *) arg0) + 8)) = arg2;
    *((s32 *) (((u8 *) arg0) + 0xC)) = (s32) (arg1 >> 4);
    *((s32 *) (((u8 *) arg0) + 0x10)) = (s32) (arg2 >> 4);
    return 1;
}
