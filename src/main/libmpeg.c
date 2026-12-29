/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libmpeg: the calls a program makes. Creating a decoder, its callbacks, getting pictures, the work area's heap. */
/* volatile in delay slots */
#include "common.h"
#include "sce_mpeg.h"

#define REG(a) (*(volatile u32 *)(a))

typedef struct {
    u32 base;
    u32 length;
    u32 next;
} Arena;

void sceIpuInit(void);
extern SceMpegPicture _sceMpegPicFrame0;
extern SceMpegPicture _sceMpegPicFrame1;
extern SceMpegPicture _sceMpegPicFrame2;
extern SceMpegPicture _sceMpegPicTop0;
extern SceMpegPicture _sceMpegPicTop1;
extern SceMpegPicture _sceMpegPicTop2;
extern SceMpegPicture _sceMpegPicBottom0;
extern SceMpegPicture _sceMpegPicBottom1;
extern SceMpegPicture _sceMpegPicBottom2;
void _sceMpegInitMbBuf(void);
void _sceMpegDefaultStopDMA(void);
void _sceMpegDefaultRestartDMA(void);
extern u32 _sceMpegInputBuf;
extern u32 _sceMpegInputSize;
void _sceMpegSendBsChain(u32, s32);
extern void _sceMpegResetMpeg2Flag();
extern void _sceMpegResetIpu();
extern s32 _sceMpegBitstreamFramenum;

void sceMpegReset(sceMpeg *d);
s32 sceMpegClearRefBuff(sceMpeg *mp);
void _sceMpegHeapInit(void *arg0, s32 arg1, s32 arg2);
void _sceMpegHeapMark(void *arg0);
u32 _sceMpegHeapAlloc(Arena *arena, u32 size, u32 align);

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

/* libmpeg declares int sceMpegInit(void); nothing here sets the result */
s32 sceMpegInit(void) {
    DIntr();
    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B000) &= ~0x100;
    REG(0x1000B400) &= ~0x100;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    EIntr();
    REG(0x1000B020) = 0;
    *(volatile u32 *)0x1000B420 = 0;
    sceIpuInit();
}

s32 sceMpegCreate(sceMpeg *arg0, u32 arg1, u32 arg2) {
    SceMpegSys *s;
    u8 *heap;

    s = (SceMpegSys *)(((arg1 + 3) >> 2) * 4);
    arg2 -= (u32)s - arg1;
    if (arg2 < 0x118) {
        _sceMpegError(STR_003FFD70);
        return 0;
    }
    heap = (u8 *)s + 0x108;
    arg0->sys = s;
    _sceMpegHeapInit(heap, (s32)s + 0x118, arg2 - 0x118);
    arg0->width = 0;
    arg0->height = 0;
    arg0->frameCount = 0;
    arg0->pts = -1;
    arg0->dts = -1;
    arg0->flags = 0;
    arg0->pts2nd = -1;
    arg0->dts2nd = -1;
    arg0->flags2nd = 0;
    s->frameCenterOffset[0] = 0;
    s->frameCenterOffset[1] = 0;
    s->frameCenterOffset[2] = 0;
    s->frameCenterOffset[3] = 0;
    s->frameCenterOffset[4] = 0;
    s->frameCenterOffset[5] = 0;
    s->displayWidth = 0;
    s->displayHeight = 0;
    s->firstFieldStructure = 0;
    s->imageAddr = 0;
    s->imageWidth = 0;
    s->imageHeight = 0;
    s->imageSize = 0;
    s->unkE8 = 0;
    s->nextPtsState = 0;
    s->callbacks[0].func = 0;
    s->callbacks[1].func = 0;
    s->callbacks[4].func = 0;
    s->callbacks[5].func = 0;
    s->callbacks[6].func = 0;
    s->nextPts = -1;
    s->callbacks[2].func = (void *) _sceMpegDefaultStopDMA;
    s->callbacks[3].func = (void *) _sceMpegDefaultRestartDMA;
    s->strCallbacks = (SceMpegStrCallback *) _sceMpegHeapAlloc(heap, 0x600, 8);
    s->strCallbackCount = 0;
    s->frameBuf[0] = 0;
    s->frameBuf[1] = 0;
    s->frameBuf[2] = 0;
    s->ptsGapSet = 0;
    s->ptsGap = 0;
    s->fieldCount = 0;
    s->ptsInterpCount = 0;
    s->readyFramenum = 0;
    s->outputCsc = 1;
    _sceMpegCurMp = arg0;
    s->lastPts = -1;
    s->decodeModeI = -1;
    s->decodeModeP = -1;
    s->decodeModeB = -1;
    _sceMpegInitMbBuf();
    sceMpegReset(arg0);
    sceMpegClearRefBuff(arg0);
    _sceMpegFwdRefFrame = &_sceMpegPicFrame0;
    _sceMpegBwdRefFrame = &_sceMpegPicFrame1;
    _sceMpegAuxFrame = &_sceMpegPicFrame2;
    _sceMpegFwdRefTop = &_sceMpegPicTop0;
    _sceMpegBwdRefTop = &_sceMpegPicTop1;
    _sceMpegAuxTop = &_sceMpegPicTop2;
    _sceMpegFwdRefBottom = &_sceMpegPicBottom0;
    _sceMpegBwdRefBottom = &_sceMpegPicBottom1;
    _sceMpegAuxBottom = &_sceMpegPicBottom2;
    _sceMpegHeapMark(heap);
}

s32 sceMpegDelete(void) {
    return 0x1;
}

void sceMpegAddBs(s32 arg0, s32 arg1, s32 arg2) {
    s32 size = (arg2 + 0x13) / 16 * 16;
    _sceMpegInputBuf = arg1;
    _sceMpegInputSize = size;
    _sceMpegSendBsChain(arg1, size);
}

s32 sceMpegGetPicture(sceMpeg *mp, s32 arg1, s32 arg2) {
    SceMpegSys *s = mp->sys;
    arg1 = (arg1 & 0x0FFFFFFF) | 0x20000000;
    s->outputCsc = 1;
    s->imageAddr = arg1;
    s->imageSize = arg2;
    s->imageHeight = 0;
    s->imageWidth = 0;
    return _sceMpegDecodeNextPicture(mp);
}

s32 sceMpegGetPictureRAW8(sceMpeg *mp, u32 arg1, s32 arg2) {
    SceMpegSys *c = mp->sys;
    c->imageSize = arg2;
    c->imageAddr = (arg1 & 0x0FFFFFFF) | 0x20000000;
    c->outputCsc = 0;
    c->imageHeight = 0;
    c->imageWidth = 0;
    return _sceMpegDecodeNextPicture(mp);
}

void sceMpegGetPictureRAW8xy(sceMpeg *mp, s32 arg1, s32 arg2, s32 arg3) {
    SceMpegSys *c;
    s32 size = arg2 * arg3;
    arg2 *= 16;
    arg1 = (arg1 & 0x0FFFFFFF) | 0x20000000;
    c = mp->sys;
    arg3 *= 16;
    c->imageHeight = arg3;
    c->imageAddr = arg1;
    c->imageSize = size;
    c->imageWidth = arg2;
    do {
        c->outputCsc = 0;
        _sceMpegDecodeNextPicture(mp, arg1, arg2, arg3, size);
    } while (0);
}

void sceMpegSetDecodeMode(sceMpeg *d, s32 a, s32 b, s32 c) {
    SceMpegSys *state = d->sys;

    state->decodeModeI = a;
    state->decodeModeP = b;
    state->decodeModeB = c;
}

void sceMpegGetDecodeMode(sceMpeg *d, s32 *a, s32 *b, s32 *c) {
    SceMpegSys *state = d->sys;

    *a = state->decodeModeI;
    *b = state->decodeModeP;
    *c = state->decodeModeB;
}

s32 sceMpegIsEnd(sceMpeg *d) {
    return d->sys->isEnd;
}

s32 sceMpegIsRefBuffEmpty(sceMpeg *d) {
    return d->sys->sequenceFramenum == 0;
}

void sceMpegReset(sceMpeg *d) {
    SceMpegSys *state = d->sys;

    state->isEnd = 0;
    state->sequenceFramenum = 0;
    state->outputState = 0;
    d->frameCount = 0;
    state->lastPts = -1;
    state->readyFramenum = 0;
    _sceMpegResetIpu();
    _sceMpegBitstreamFramenum = 0;
    _sceMpegResetMpeg2Flag();
}

s32 sceMpegClearRefBuff(sceMpeg *mp) {
    if (_sceMpegFwdRefFrame != 0) {
        _sceMpegFwdRefFrame->ref = 0;
    }
    if (_sceMpegFwdRefTop != 0) {
        _sceMpegFwdRefTop->ref = 0;
    }
    if (_sceMpegFwdRefBottom != 0) {
        _sceMpegFwdRefBottom->ref = 0;
    }
    if (_sceMpegBwdRefFrame != 0) {
        _sceMpegBwdRefFrame->ref = 0;
    }
    if (_sceMpegBwdRefTop != 0) {
        _sceMpegBwdRefTop->ref = 0;
    }
    if (_sceMpegBwdRefBottom != 0) {
        _sceMpegBwdRefBottom->ref = 0;
    }
    return 1;
}

SceMpegCbFunc sceMpegAddCallback(sceMpeg *mp, s32 type, SceMpegCbFunc func, void *data) {
    SceMpegSys *p = mp->sys;
    SceMpegCbFunc old;

    p->callbacks[type].data = data;
    old = p->callbacks[type].func;
    p->callbacks[type].func = func;
    return old;
}

s32 _sceMpegDoCallback(sceMpeg *mp, s32 *type) {
    s32 ret = 0;
    SceMpegSys *t;
    if (mp != ((void *)0)) {
        t = mp->sys;
        if (t != ((void *)0)) {
            if (t->callbacks[*type].func != ((void *)0)) {
                ret = t->callbacks[*type].func(mp, type, t->callbacks[*type].data);
            }
        }
    }
    return ret;
}

void _sceMpegCallNodata(s32 a0) {
    s32 buf[8];
    buf[0] = 1;
    _sceMpegDoCallback(a0, buf);
}

void sceMpegSetDefaultPtsGap(sceMpeg *d, s64 value) {
    SceMpegSys *state = d->sys;

    state->ptsGapSet = 1;
    state->ptsGap = value;
}

void sceMpegResetDefaultPtsGap(void *arg0) {
    void *temp_v0;
    temp_v0 = *((void **) (((u8 *) arg0) + 0x40));
    *((s32 *) (((u8 *) temp_v0) + 0x70)) = 0;
    *((s64 *) (((u8 *) temp_v0) + 0x78)) = 0;
}

void _sceMpegSetImageAddr(s32 arg0) {
    *(s32 *)((u8 *)(*(void **)((u8 *)(_sceMpegCurMp) + 0x40)) + 0xD8) = arg0;
}

s32 sceMpegDispWidth(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xCC);
}

s32 sceMpegDispHeight(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 0xD0);
}

s32 sceMpegDispCenterOffX(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 sceMpegDispCenterOffY(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x40) + 0xB4;
}

s32 _sceMpegSetBrokenLink(void *arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)(arg0) + 0x40);
    temp_v0 = *(s32 *)((u8 *)(temp_v1) + 0xE8);
    *(s32 *)((u8 *)(temp_v1) + 0xE8) = arg1;
    return temp_v0;
}

void _sceMpegSetNextPts(void *arg0, s64 arg1) {
    void *temp_v1;
    temp_v1 = *((void **) (((u8 *) arg0) + 0x40));
    *((s64 *) (((u8 *) temp_v1) + 0xF0)) = arg1;
    *((s32 *) (((u8 *) temp_v1) + 0xF8)) = 1;
}

void _sceMpegHeapInit(void *arg0, s32 arg1, s32 arg2) {
    *((s32 *) (((u8 *) arg0) + 4)) = arg2;
    *((s32 *) (((u8 *) arg0) + 0)) = arg1;
    *((s32 *) (((u8 *) arg0) + 8)) = arg1;
    *((s32 *) (((u8 *) arg0) + 0xC)) = arg1;
}

void _sceMpegHeapMark(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) *(s32 *)((u8 *)(arg0) + 8);
}

void _sceMpegHeapRelease(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0xC);
}

u32 _sceMpegHeapAlloc(Arena *arena, u32 size, u32 align) {
    u32 start;
    u32 end;

    start = (arena->next + align - 1) / align * align;
    end = start + size;
    if (arena->base + arena->length >= end) {
        arena->next = end;
        return start;
    }
    _sceMpegError(STR_003FFD98);
    return 0;
}
