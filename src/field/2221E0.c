#include "common.h"
#pragma cc 991111-01
#include "slots.h"

#define fabsf __builtin_fabsf

extern s32 gFogDirty;
extern f32 gFogTable[128];
extern f32 gFogNear;
extern f32 gFogNearStep;
extern f32 gFogFar;
extern f32 gFogFarStep;

/*
 * Fog from amount `lo` at distance `near` to `hi` at `far`: fills the table of
 * 128 amounts, whose distances shrink by a sixteenth of a power of two a step.
 */
void FogSetRange(f32 near, f32 lo, f32 far, f32 hi) {
    s32 i;
    f32 inv;
    f32 step;
    f32 x;
    f32 dist;
    f32 amount;
    f32 range;
    f32 loPart;

    gFogNear = near;
    gFogNearStep = lo;
    gFogFar = far;
    gFogFarStep = hi;
    gFogDirty = 1;
    for (i = 127; i >= 0; i--) {
        gFogTable[i] = 0.0f;
    }
    inv = 1.0f / far;
    step = (*(f32 (**)(f32, f32)) powfSlot)(2.0f, 1.0f / 16.0f);
    range = fabsf(far - near);
    x = 1.0f;
    for (i = 0; i < 128; i++) {
        dist = 1.0f / (inv * x);
        if (dist < fabsf(near)) {
            break;
        }
        loPart = (fabsf(far) - dist) / range * lo;
        amount = (dist - fabsf(near)) / range * hi + loPart;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        if (amount < lo) {
            amount = lo;
        }
        gFogTable[i] = amount;
        x *= step;
    }
    for (; i < 128; i++) {
        gFogTable[i] = lo;
    }
    njSetFogDensity(thFogDensityFromDepth(-far));
}
