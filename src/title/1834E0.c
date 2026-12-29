#include "common.h"
#include "slots.h"

extern s32 InvSqrt();

void VecSnapToAxisSnd(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 z = in[1];
    f32 y = in[0];
    f32 len = x * x + z * z;
    f32 s;
    f32 angle;

    s = InvSqrt(len);
    z *= s;
    x *= s;
    (*(void (**)(f32))sqrtfSlot)(len);
    angle = acosf(-z);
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
