/* The black overlay over the picture and its fades. */
#include "common.h"
#include "fade.h"
#include "slots.h"

extern s8 gFadeMode;
extern f32 gFadeStep;
extern f32 gFadeLevel; /* the overlay's alpha */

void func_001085E0(void) {
}

/* starts a fade, or with FADE_BLACK puts the black overlay up at once */
void FadeStart(s8 mode, f32 step) {
    s16 reset = -1; /* matching quirk: with a literal -1 the call passes a constant */

    gFadeMode = mode;
    gFadeStep = step;
    if (mode == reset) {
        (*(void (**)(s8))njFadeEnableSlot)(mode);
        gFadeMode = 0;
        gFadeLevel = 1.0f;
        thSetFadeColor(0xFF000000);
        thSetFadeAlpha(gFadeLevel);
    }
}

/* steps a fade; returns which one is running */
s32 FadeUpdate(void) {
    s32 state = 0;

    switch (gFadeMode) {
    case FADE_IN:
        state = FADE_IN;
        gFadeLevel -= gFadeStep;
        if (gFadeLevel <= 0.0f) {
            gFadeLevel = 0.0f;
            gFadeMode = 0;
        }
        thSetFadeAlpha(gFadeLevel);
        break;
    case FADE_OUT:
        state = FADE_OUT;
        gFadeLevel += gFadeStep;
        if (1.0f <= gFadeLevel) {
            gFadeLevel = 1.0f;
            gFadeMode = 0;
        }
        thSetFadeAlpha(gFadeLevel);
        break;
    }
    return state;
}
