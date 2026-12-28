#include "common.h"

extern s8 gFadeMode;
extern f32 gFadeStep;
extern f32 gFadeLevel;

s32 FadeUpdate(void) {
    s32 state = 0;

    switch (gFadeMode) {
    case 1:
        state = 1;
        gFadeLevel -= gFadeStep;
        if (gFadeLevel <= 0.0f) {
            gFadeLevel = 0.0f;
            gFadeMode = 0;
        }
        (*(void (**)(f32))0x100650)(gFadeLevel);
        break;
    case 2:
        state = 2;
        gFadeLevel += gFadeStep;
        if (1.0f <= gFadeLevel) {
            gFadeLevel = 1.0f;
            gFadeMode = 0;
        }
        (*(void (**)(f32))0x100650)(gFadeLevel);
        break;
    }
    return state;
}
