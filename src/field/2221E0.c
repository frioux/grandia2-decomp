#include "common.h"
#pragma cc 991111-01
#include "slots.h"

#define fabsf __builtin_fabsf

extern s32 D_00249514;
extern f32 D_00249518[128];
extern f32 D_0023B160;
extern f32 D_0023B164;
extern f32 D_0023B168;
extern f32 D_0023B16C;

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

    D_0023B160 = near;
    D_0023B164 = lo;
    D_0023B168 = far;
    D_0023B16C = hi;
    D_00249514 = 1;
    for (i = 127; i >= 0; i--) {
        D_00249518[i] = 0.0f;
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
        D_00249518[i] = amount;
        x *= step;
    }
    for (; i < 128; i++) {
        D_00249518[i] = lo;
    }
    (*(void (**)(s32)) func_0025CCC0Slot)(func_002590B0(-far));
}
