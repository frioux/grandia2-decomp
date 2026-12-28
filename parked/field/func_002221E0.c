/* score 530 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

extern s32 D_00249514;
extern f32 D_00249518[128];
extern f32 D_0023B160;
extern f32 D_0023B164;
extern f32 D_0023B168;
extern f32 D_0023B16C;

inline void (**inline_fn())(s32) {
    return (void (**)(s32)) func_0025CCC0Slot;
}

void func_002221E0(f32 near, f32 lo, f32 far, f32 hi) {
    s32 i;
    f32 inv;
    f32 step;
    f32 x;
    f32 t;
    f32 value;
    float new_var;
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
    inv = (new_var = 1.0f / far);
    step = (*((f32 (**)(f32, f32)) powfSlot))(2.0f, 0.0625f);
    x = 1.0f;
    for (i = 0; i < 128; i++) {
        new_var = 1.0f / (inv * x);
        t = new_var;
        if (t < absNear) {
            break;
        }
        value = (((__builtin_fabsf(far) - t) / __builtin_fabsf(span)) * lo) + (hi * ((t - absNear) / __builtin_fabsf(span)));
        if (1.0f < value) {
            value = 1.0f;
        }
        if (value < lo) {
            value = lo;
        }
        D_00249518[i] = value;
        x = x * step;
    }
    for (; i < 128; i++) {
        D_00249518[i] = lo;
    }
    (*inline_fn())(func_002590B0(-far));
}
