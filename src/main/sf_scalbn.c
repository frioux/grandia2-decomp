/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

f32 copysignf(f32, f32);
f32 scalbnf(f32, s32);
f32 scalbnf(f32 x, s32 n) {
    s32 k, ix;
    GET_FLOAT_WORD(ix, x);
    k = (ix & 0x7f800000) >> 23;
    if (k == 0) {
        if ((ix & 0x7fffffff) == 0) return x;
        x *= 3.355443200e+07f;
        GET_FLOAT_WORD(ix, x);
        k = ((ix & 0x7f800000) >> 23) - 25;
        if (n < -50000) return 1.0e-30f * x;
    }
    if (k == 0xff) return x + x;
    k = k + n;
    if (k > 0xfe) return 1.0e+30f * copysignf(1.0e+30f, x);
    if (k > 0) {
        SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
        return x;
    }
    if (k <= -25) {
        if (n > 50000)
            return 1.0e+30f * copysignf(1.0e+30f, x);
        else
            return 1.0e-30f * copysignf(1.0e-30f, x);
    }
    k += 25;
    SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
    return x * 2.9802322388e-08f;
}
