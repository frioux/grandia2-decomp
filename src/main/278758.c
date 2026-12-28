#include "common.h"

extern void switchThread();
extern void videoDecProceedAudio();
extern void viBufAddDMA(s32 *);
extern s32 movVideoDecViBuf;
extern void viBufStopDMA(s32 *);
extern void viBufRestartDMA(s32 *);
extern void iopUpdate();

s32 func_00278758(void) {
    return 0x1;
}

s32 mpegNodata(void) {
    videoDecProceedAudio();
    switchThread();
    viBufAddDMA(&movVideoDecViBuf);
    return 1;
}

s32 mpegStopDMA(void) {
    viBufStopDMA(&movVideoDecViBuf);
    return 1;
}

s32 mpegRestartDMA(void) {
    viBufRestartDMA(&movVideoDecViBuf);
    return 1;
}

s32 mpegBackground(void) {
    s32 var_v0;

    iopUpdate();
    var_v0 = 0x18F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
    return 1;
}
