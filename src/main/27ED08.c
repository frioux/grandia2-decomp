/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d, i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

f32 func_0027E748(f32) __attribute__((const));
f32 expm1f(f32);

f32 tanhf(f32 x) {
    f32 t, z;
    s32 jx, ix;
    GET_FLOAT_WORD(jx, x);
    ix = jx & 0x7fffffff;
    if (ix >= 0x7f800000) {
        if (jx >= 0) return 1.0f / x + 1.0f;
        else return 1.0f / x - 1.0f;
    }
    if (ix < 0x41b00000) {
        if (ix < 0x24000000)
            return x * (1.0f + x);
        if (ix >= 0x3f800000) {
            t = expm1f(2.0f * func_0027E748(x));
            z = 1.0f - 2.0f / (t + 2.0f);
        } else {
            t = expm1f(-2.0f * func_0027E748(x));
            z = -t / (t + 2.0f);
        }
    } else {
        z = 1.0f - 1.0e-30f;
    }
    return (jx >= 0) ? z : -z;
}
