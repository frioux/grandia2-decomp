#include "common.h"
/* G: 8 */

extern s32 videoDecInputCount();
extern s32 sceMpegIsRefBuffEmpty(s32);

s32 videoDecIsFlushed(s32 arg0) {
    s32 result = 0;

    if (videoDecInputCount(arg0) == 0) {
        result = sceMpegIsRefBuffEmpty(arg0) != 0;
    }
    return result;
}

typedef struct  {
    s32 unk0[0x12];
    u8 mpeg[0x60];
    s32 unkA8;
} S;
typedef struct  {
    s32 unk0[4];
    volatile s32 count;
} Q;
extern Q movVoBuf;
extern s32 viBufReset(u8 *);
extern s32 voBufReset(Q *);
extern s32 decBs0(void *);
extern s32 switchThread(void);
extern s32 videoDecSetState(S *, s32);

void videoDecMain(S *s) {
    viBufReset(((u8 *) s) + 0x48);
    voBufReset(&movVoBuf);
    decBs0(s);
    while ((movVoBuf.count != 0) && (s->unkA8 != 1)) {
        switchThread();
    }
    videoDecSetState(s, 3);
}

extern s32 movDispDirty;
extern s32 videoDecGetState(void *);
extern s32 sceMpegGetPicture(void *, u8 *, s32);
extern s32 sceMpegIsEnd(void *);
extern u8 *voBufGetData(u8 *);
extern void movErrMessage(const char *);
extern void voBufIncCount(u8 *);
extern void sceMpegReset(void *);

typedef struct {
    s32 width;
    s32 height;
    s32 frameCount;
} Mpeg;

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
