/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#include "fdlibm.h"

extern f32 __logf_minf;
f32 __ieee754_logf(f32 x) {
    f32 hfsq, f, s, z, R, w, t1, t2, dk;
    s32 k, ix, i, j;

    GET_FLOAT_WORD(ix, x);

    k = 0;
    if (ix < 0x00800000) {
        if ((ix & 0x7fffffff) == 0) {
            return __logf_minf;
        }
        if (ix < 0) {
            return (x - x) / 0.0f;
        }
        k -= 25;
        x *= 3.355443200e+07f;
        GET_FLOAT_WORD(ix, x);
    }
    if (ix >= 0x7f800000) {
        return x + x;
    }
    k += (ix >> 23) - 127;
    ix &= 0x007fffff;
    i = (ix + (0x95f64 << 3)) & 0x800000;
    SET_FLOAT_WORD(x, ix | (i ^ 0x3f800000));
    k += (i >> 23);
    f = x - 1.0f;
    if ((0x007fffff & (15 + ix)) < 16) {
        if (f == 0.0f) {
            if (k == 0) {
                return 0.0f;
            } else {
                dk = (f32)k;
                return dk * 6.9313812256e-01f + dk * 9.0580006145e-06f;
            }
        }
        R = f * f * (0.5f - 0.33333333333333333f * f);
        if (k == 0) {
            return f - R;
        } else {
            dk = (f32)k;
            return dk * 6.9313812256e-01f - ((R - dk * 9.0580006145e-06f) - f);
        }
    }
    s = f / (2.0f + f);
    dk = (f32)k;
    z = s * s;
    i = ix - (0x6147a << 3);
    w = z * z;
    j = (0x6b851 << 3) - ix;
    t1 = w * (4.0000000596e-01f + w * (2.2222198546e-01f + w * 1.5313838422e-01f));
    t2 = z * (6.6666668653e-01f + w * (2.8571429849e-01f + w * (1.8183572590e-01f + w * 1.4798198640e-01f)));
    i |= j;
    R = t2 + t1;
    if (i > 0) {
        hfsq = 0.5f * f * f;
        if (k == 0) {
            return f - (hfsq - s * (hfsq + R));
        } else {
            return dk * 6.9313812256e-01f - ((hfsq - (s * (hfsq + R) + dk * 9.0580006145e-06f)) - f);
        }
    } else {
        if (k == 0) {
            return f - s * (f - R);
        } else {
            return dk * 6.9313812256e-01f - ((s * (f - R) - dk * 9.0580006145e-06f) - f);
        }
    }
}
