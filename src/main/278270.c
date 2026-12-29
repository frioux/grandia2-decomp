#include "common.h"

extern void sceMpegCreate(void *);
extern void sceMpegAddCallback(void *, s32, void (*)(void), s32);
extern void mpegError(void), mpegNodata(void), mpegStopDMA(void), mpegRestartDMA(void), mpegBackground(void), mpegTS(void);
extern void videoDecReset(void *);
extern void viBufCreate(void *, s32, s32, s32, s32, s32);

typedef struct {
    u8 pad[0x48];
} M;

s32 videoDecCreate(M *m, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    sceMpegCreate(m);
    sceMpegAddCallback(m, 0, mpegError, 0);
    sceMpegAddCallback(m, 1, mpegNodata, 0);
    sceMpegAddCallback(m, 2, mpegStopDMA, 0);
    sceMpegAddCallback(m, 3, mpegRestartDMA, 0);
    sceMpegAddCallback(m, 4, mpegBackground, 0);
    sceMpegAddCallback(m, 5, mpegTS, 0);
    videoDecReset(m);
    viBufCreate(m + 1, a3, t0, t1, t2, t3);
    return 1;
}
