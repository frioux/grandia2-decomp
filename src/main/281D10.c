/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#pragma cc 991111-01
#include "common.h"

f32 __ieee754_log10f(f32);
f32 __ieee754_logf(f32);
extern const f32 _log10fNegInf;
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
f32 __ieee754_log10f(f32 x) {
    f32 y, z;
    s32 i, k, hx;

    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (hx) = gf_u.word; } while (0);

    k = 0;
    if (hx < 0x00800000) {
        if (((hx & 0x7fffffff)) == 0)
            return _log10fNegInf;
        if (hx < 0) return (x - x) / 0.0f;
        k -= 25;
        x *= 3.3554432000e+07f;
        do { ieee_float_shape_type gf_u; gf_u.value = ( x); (hx) = gf_u.word; } while (0);
    }
    if (hx >= 0x7f800000) return x + x;
    k += (hx >> 23) - 127;
    i = ((u32)k & 0x80000000) >> 31;
    hx = (hx & 0x007fffff) | ((0x7f - i) << 23);
    y = (f32)(k + i);
    do { ieee_float_shape_type sf_u; sf_u.word = ( hx); (x) = sf_u.value; } while (0);
    z = y * (7.9034151668e-07f) + (4.3429449201e-01f) * __ieee754_logf(x);
    return z + y * (3.0102920532e-01f);
}
