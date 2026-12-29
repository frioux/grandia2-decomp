/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"
#pragma cc 991111-01

f32 func_0027E748(f32) __attribute__((const));
f32 expm1f(f32);
f32 __ieee754_expf(f32);

f32 __ieee754_sinhf(f32 x) {
    f32 t, w, h;
    s32 ix, jx;
    GET_FLOAT_WORD(jx, x);
    ix = jx & 0x7fffffff;
    if (ix >= 0x7f800000) return x + x;
    h = 0.5f;
    if (jx < 0) h = -h;
    if (ix < 0x41b00000) {
        if (ix < 0x31800000)
            if (1.0e37f + x > 1.0f) return x;
        t = expm1f(func_0027E748(x));
        if (ix < 0x3f800000) return h * (2.0f * t - t * t / (t + 1.0f));
        return h * (t + t / (t + 1.0f));
    }
    if (ix < 0x42b17180) return h * __ieee754_expf(func_0027E748(x));
    if (ix <= 0x42b2d4fc) {
        w = __ieee754_expf(0.5f * func_0027E748(x));
        t = h * w;
        return t * w;
    }
    return x * 1.0e37f;
}
