/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#pragma cc 991111-01
#include "common.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d, i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

f32 func_0027E748(f32) __attribute__((const));
f32 expm1f(f32);
f32 __ieee754_expf(f32);
extern const f32 D_003FF05C;

f32 __ieee754_coshf(f32 x) {
    f32 t, w;
    s32 ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    if (ix >= 0x7f800000) return x * x;
    if (ix < 0x3eb17218) {
        t = expm1f(func_0027E748(x));
        w = 1.0f + t;
        if (ix < 0x24000000) return w;
        return 1.0f + (t * t) / (w + w);
    }
    if (ix < 0x41b00000) {
        t = __ieee754_expf(func_0027E748(x));
        return 0.5f * t + 0.5f / t;
    }
    if (ix < 0x42b17180) return 0.5f * __ieee754_expf(func_0027E748(x));
    if (ix <= 0x42b2d4fc) {
        w = __ieee754_expf(0.5f * func_0027E748(x));
        t = 0.5f * w;
        return t * w;
    }
    return D_003FF05C;
}
