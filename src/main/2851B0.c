/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d, i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

f32 expm1f(f32 x) {
    f32 y, hi, lo, c, t, e, hxs, hfx, r1;
    s32 k, xsb;
    u32 hx;
    GET_FLOAT_WORD(hx, x);
    xsb = hx & 0x80000000;
    if (xsb == 0) y = x; else y = -x;
    hx &= 0x7fffffff;
    if (hx >= 0x4195b844) {
        if (hx >= 0x42b17218) {
            if (hx > 0x7f800000)
                return x + x;
            if (hx == 0x7f800000)
                return (xsb == 0) ? x : -1.0f;
            if (x > 8.8721679688e+01f) return 1.0e+30f * 1.0e+30f;
        }
        if (xsb != 0) {
            if (x + 1.0e-30f < 0.0f)
                return 1.0e-30f - 1.0f;
        }
    }
    if (hx > 0x3eb17218) {
        if (hx < 0x3F851592) {
            if (xsb == 0)
                { hi = x - 6.9313812256e-01f; lo = 9.0580006145e-06f; k = 1; }
            else
                { hi = x + 6.9313812256e-01f; lo = -9.0580006145e-06f; k = -1; }
        } else {
            k = 1.4426950216e+00f * x + ((xsb == 0) ? 0.5f : -0.5f);
            t = k;
            hi = x - t * 6.9313812256e-01f;
            lo = t * 9.0580006145e-06f;
        }
        x = hi - lo;
        c = (hi - x) - lo;
    }
    else if (hx < 0x33000000) {
        t = 1.0e+30f + x;
        return x - (t - (1.0e+30f + x));
    }
    else k = 0;
    hfx = 0.5f * x;
    hxs = x * hfx;
    r1 = 1.0f + hxs * (-3.3333335072e-02f + hxs * (1.5873016091e-03f + hxs * (-7.9365076090e-05f + hxs * (4.0082177293e-06f + hxs * -2.0109921195e-07f))));
    t = 3.0f - r1 * hfx;
    e = hxs * ((r1 - t) / (6.0f - x * t));
    if (k == 0) return x - (x * e - hxs);
    else {
        e = (x * (e - c) - c);
        e -= hxs;
        if (k == -1) return 0.5f * (x - e) - 0.5f;
        if (k == 1)
            if (x < -0.25f) return -2.0f * (e - (x + 0.5f));
            else return 1.0f + 2.0f * (x - e);
        if (k <= -2 || k > 56) {
            s32 i;
            y = 1.0f - (e - x);
            GET_FLOAT_WORD(i, y);
            SET_FLOAT_WORD(y, i + (k << 23));
            return y - 1.0f;
        }
        t = 1.0f;
        if (k < 23) {
            s32 i;
            SET_FLOAT_WORD(t, 0x3f800000 - (0x1000000 >> k));
            y = t - (e - x);
            GET_FLOAT_WORD(i, y);
            SET_FLOAT_WORD(y, i + (k << 23));
        } else {
            s32 i;
            SET_FLOAT_WORD(t, ((0x7f - k) << 23));
            y = x - (e + t);
            y += 1.0f;
            GET_FLOAT_WORD(i, y);
            SET_FLOAT_WORD(y, i + (k << 23));
        }
    }
    return y;
}
