#include "common.h"

extern u16 gMovieKeepDisplay;
extern void MovieDiscErrorCallback(s32 arg0, s32 arg1);
extern void MovieVsyncCallback(void);

void MovieInitDisplay(void) {
    s32 height = 0x38;
    f32 scale;

    (*(void (**)(s32))0x100958)(0);
    switch ((*(u32 (**)(void))0x10175C)()) {
    case 1:
        scale = 1.0f;
        height = 1;
        break;
    case 0:
        scale = 0.91f;
        break;
    case 2:
        scale = 1.09f;
        height = 0x3A;
        break;
    }
    (*(void (**)(f32, f32))0x100950)(1.0f, scale);
    (*(void (**)(s32, s32, s32))0x10043C)(height, 5, 2);
    if (gMovieKeepDisplay == 0) {
        (*(void (**)(s32, s32, s32, s32, s32))0x10072C)(0xFFF3CB00, 0, 0x30D40, 0, 0);
        (*(void (**)(s32, s32, s32))0x100714)(0, 0, 0);
        (*(void (**)(s32))0x100830)(0xC);
    }
    (*(void (**)(u32, s32))0x10097C)(0xFFFFFFFFu, 0x602000);
    (*(void (**)(void *, s32))0x10032C)(MovieDiscErrorCallback, 0);
    (*(void (**)(void *))0x100A3C)(MovieVsyncCallback);
    (*(void (**)(s32, s32, s32))0x100954)(0, 0, 0);
}
