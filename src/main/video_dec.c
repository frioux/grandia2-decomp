/* The movie's picture decoder. */
/* G: 8 */
#include "common.h"
#include "movie.h"

typedef struct {
    char c[4];
} __attribute__((packed)) T;

typedef struct {
    s32 width;
    s32 height;
    s32 frameCount;
} Mpeg;

extern void viBufBeginPut(u8 *, u8 **, s32 *, u8 **, s32 *);
extern void viBufEndPut(u8 *, s32);
extern void sceMpegCreate(void *);
extern void sceMpegAddCallback(void *, s32, void (*)(void), s32);
extern void mpegError(void), mpegNodata(void), mpegStopDMA(void), mpegRestartDMA(void), mpegBackground(void), mpegTS(void);
extern void viBufCreate(void *, s32, s32, s32, s32, s32);
extern void sceMpegSetDecodeMode(void);
extern void sceMpegAddStrCallback();
extern void viBufDelete(s32);
extern void sceMpegDelete(s32);
extern u8 movVideoDecViBuf[];
extern void viBufPutTs(u8 *, MovTimeStamp *);
extern s32 viBufCount(s32);
extern T movSeqEndCode[]; /* unsized: it is not in small data */
extern char movVideoDec[];
extern s32 videoDecCopy2area(u32, s32, u32, s32, T *, s32, s32, s32);
extern void viBufFlush(void *);
extern s32 sceMpegIsRefBuffEmpty(s32);
extern VoBuf movVoBuf;
extern s32 viBufReset(u8 *);
extern s32 voBufReset(VoBuf *);
extern s32 switchThread(void);
extern s32 movDispDirty;
extern s32 sceMpegGetPicture(void *, u8 *, s32);
extern s32 sceMpegIsEnd(void *);
extern u8 *voBufGetData(u8 *);
extern void movErrMessage(const char *);
extern void voBufIncCount(u8 *);
extern void sceMpegReset(void *);

s32 videoDecReset(void *arg0);
s32 decBs0(void *arg);

s32 videoDecCreate(VideoDec *m, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    sceMpegCreate(m);
    sceMpegAddCallback(m, 0, mpegError, 0);
    sceMpegAddCallback(m, 1, mpegNodata, 0);
    sceMpegAddCallback(m, 2, mpegStopDMA, 0);
    sceMpegAddCallback(m, 3, mpegRestartDMA, 0);
    sceMpegAddCallback(m, 4, mpegBackground, 0);
    sceMpegAddCallback(m, 5, mpegTS, 0);
    videoDecReset(m);
    viBufCreate(&m->viBuf, a3, t0, t1, t2, t3);
    return 1;
}

void videoDecSetDecodeMode(void) {
    sceMpegSetDecodeMode();
}

s32 videoDecSetStream(void) {
    sceMpegAddStrCallback();
    return 1;
}

void videoDecBeginPut(u8 *vd, u8 **ptr0, s32 *len0, u8 **ptr1, s32 *len1) {
    viBufBeginPut(vd + 0x48, ptr0, len0, ptr1, len1);
}

void videoDecEndPut(u8 *vd, s32 size) {
    viBufEndPut(vd + 0x48, size);
}

s32 videoDecReset(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 0;
    return 0;
}

s32 videoDecDelete(s32 arg0) {
    viBufDelete(arg0 + 0x48);
    sceMpegDelete(arg0);
    return 1;
}

s32 videoDecAbort(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xA8) = 1;
    return 0;
}

s32 videoDecGetState(u8 *p) {
    return *(s32 *)(p + 0xA8);
}

s32 videoDecSetState(u8 *p, s32 value) {
    s32 old = *(s32 *)(p + 0xA8);

    *(s32 *)(p + 0xA8) = value;
    return old;
}

void videoDecPutTs(u8 *s, s64 a, s64 b, s32 c, s32 d) {
    MovTimeStamp m;

    m.pts = a;
    m.dts = b;
    m.pos = c - *(s32 *)(s + 0x48);
    m.len = d;
    viBufPutTs(movVideoDecViBuf, &m);
}

s32 videoDecInputCount(s32 arg0) {
    return viBufCount(arg0 + 0x48);
}

s32 videoDecInputSpaceCount(void *p) {
    s32 a, b, c, d;

    videoDecBeginPut(p, (u8 **)&a, &b, (u8 **)&c, &d);
    return b + d;
}

s32 videoDecFlush(VideoDec *s) {
    T tag = movSeqEndCode[0];
    u32 a0;
    s32 n0;
    u32 a1;
    s32 n1;
    s32 r;

    videoDecBeginPut((u8 *)s, (u8 **)&a0, &n0, (u8 **)&a1, &n1);
    if (n0 + n1 < 4) {
        return 0;
    }
    r = videoDecCopy2area((a0 & 0xFFFFFFF) | 0x20000000, n0, (a1 & 0xFFFFFFF) | 0x20000000, n1, &tag, 4, 0, 0);
    videoDecEndPut((u8 *)movVideoDec, r);
    viBufFlush(&s->viBuf);
    if (s->state == 0) {
        s->state = 2;
    }
    return 1;
}

s32 videoDecIsFlushed(s32 arg0) {
    s32 result = 0;

    if (videoDecInputCount(arg0) == 0) {
        result = sceMpegIsRefBuffEmpty(arg0) != 0;
    }
    return result;
}

void videoDecMain(VideoDec *s) {
    viBufReset(((u8 *) s) + 0x48);
    voBufReset(&movVoBuf);
    decBs0(s);
    while ((movVoBuf.count != 0) && (s->state != 1)) {
        switchThread();
    }
    videoDecSetState(s, 3);
}

s32 decBs0(void *arg) {
    Mpeg *mp = arg;
    s32 ret;
    u8 *v;

    ret = 1;
    while (sceMpegIsEnd(mp) == 0) {
        if (videoDecGetState(mp) == 1) {
            ret = -1;
            break;
        }
        while ((v = voBufGetData((u8 *)&movVoBuf)) == 0) {
            switchThread();
        }
        if (sceMpegGetPicture(mp, v, 0x230) < 0) {
            movErrMessage(STR_003FE918);
        }
        if (mp->frameCount == 0 || movDispDirty != 0) {
            movDispDirty = 0;
        }
        voBufIncCount((u8 *)&movVoBuf);
        switchThread();
    }
    sceMpegReset(mp);
    return ret;
}
