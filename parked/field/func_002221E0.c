/* score 575 - same size, register allocation and instruction order differ */
#include "common.h"

extern s32 D_00249514;
extern f32 D_00249518[128];
extern f32 D_0023B160;
extern f32 D_0023B164;
extern f32 D_0023B168;
extern f32 D_0023B16C;

void func_002221E0(f32 near, f32 lo, f32 far, f32 hi) {
    s32 i;
    f32 inv;
    f32 step;
    f32 x;
    f32 t;
    f32 value;

    f32 absNear = __builtin_fabsf(near);
    f32 span = far - near;

    D_00249514 = 1;
    D_0023B160 = near;
    D_0023B164 = lo;
    D_0023B168 = far;
    D_0023B16C = hi;
    for (i = 127; i >= 0; i--) {
        D_00249518[i] = 0.0f;
    }
    inv = 1.0f / far;
    step = (*(f32 (**)(f32, f32))0x101968)(2.0f, 0.0625f);
    x = 1.0f;
    for (i = 0; i < 128; i++) {
        t = 1.0f / (inv * x);
        if (t < absNear) {
            break;
        }
        value = (__builtin_fabsf(far) - t) / __builtin_fabsf(span) * lo + (t - absNear) / __builtin_fabsf(span) * hi;
        if (1.0f < value) {
            value = 1.0f;
        }
        if (value < lo) {
            value = lo;
        }
        D_00249518[i] = value;
        x *= step;
    }
    for (; i < 128; i++) {
        D_00249518[i] = lo;
    }
    (*(void (**)(s32))0x1009A8)((*(s32 (**)(f32))0x100688)(-far));
}
