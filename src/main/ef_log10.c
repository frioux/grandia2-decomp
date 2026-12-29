/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#pragma cc 991111-01
#include "common.h"
#include "fdlibm.h"

f32 __ieee754_log10f(f32);
f32 __ieee754_logf(f32);
extern const f32 _log10fNegInf;
f32 __ieee754_log10f(f32 x) {
    f32 y, z;
    s32 i, k, hx;

    GET_FLOAT_WORD(hx, x);

    k = 0;
    if (hx < 0x00800000) {
        if (((hx & 0x7fffffff)) == 0)
            return _log10fNegInf;
        if (hx < 0) return (x - x) / 0.0f;
        k -= 25;
        x *= 3.3554432000e+07f;
        GET_FLOAT_WORD(hx, x);
    }
    if (hx >= 0x7f800000) return x + x;
    k += (hx >> 23) - 127;
    i = ((u32)k & 0x80000000) >> 31;
    hx = (hx & 0x007fffff) | ((0x7f - i) << 23);
    y = (f32)(k + i);
    SET_FLOAT_WORD(x, hx);
    z = y * (7.9034151668e-07f) + (4.3429449201e-01f) * __ieee754_logf(x);
    return z + y * (3.0102920532e-01f);
}
