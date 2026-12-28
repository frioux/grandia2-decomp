#include "common.h"

f32 func_00214870(f32);

/* The heading, in the game's angle units, of a direction on the ground. */
void func_001DA3B0(f32 *v, s32 *out) {
    f32 x = v[0];
    f32 z = v[2];
    f32 s = func_00214870(x * x + z * z);

    x *= s;
    z *= s;
    if (x > 0.0f) {
        out[1] = (s32)((double)(*(f32 (**)(f32))0x101904)(z) * 65536.0 / 6.283184);
    } else {
        out[1] = (s32)((double)(*(f32 (**)(f32))0x101904)(-z) * 65536.0 / 6.283184) + 0x8000;
    }
}
