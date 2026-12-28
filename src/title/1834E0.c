#include "common.h"

extern s32 func_00185F48();

void func_001834E0(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 z = in[1];
    f32 y = in[0];
    f32 len = x * x + z * z;
    f32 s;
    f32 angle;

    s = func_00185F48(len);
    z *= s;
    x *= s;
    (*(void (**)(f32))0x101994)(len);
    angle = (*(f32 (**)(f32))0x101904)(-z);
    if (angle < 0.7853981f) {
        *out++ = 0.0f;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561945f) {
        if (x < 0.0f) {
            *out = -1.0f;
        } else {
            *out = 1.0f;
        }
        out++;
        out[0] = y;
        out[1] = 0.0f;
    } else {
        *out++ = 0.0f;
        out[0] = y;
        out[1] = 1.0f;
    }
}
