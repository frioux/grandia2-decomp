#include "common.h"

extern s8 gFadeMode;
extern f32 gFadeStep;
extern f32 gFadeLevel;

void func_001085E0(void) {
}

/* mode 1 fades out the black overlay, 2 brings it back; -1 starts black */
void FadeStart(s8 mode, f32 step) {
    s16 reset = -1; /* matching quirk: with a literal -1 the call passes a constant */

    gFadeMode = mode;
    gFadeStep = step;
    if (mode == reset) {
        (*(void (**)(s8))0x100664)(mode);
        gFadeMode = 0;
        gFadeLevel = 1.0f;
        (*(void (**)(u32))0x1009A0)(0xFF000000);
        (*(void (**)(f32))0x100650)(gFadeLevel);
    }
}
