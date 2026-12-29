/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
#define GET_FLOAT_WORD(i, d) do { ieee_float_shape_type gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD(d, i) do { ieee_float_shape_type sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)

extern const f32 __ieee754_expf_halF[];
extern const f32 __ieee754_expf_ln2HI[];
extern const f32 __ieee754_expf_ln2LO[];

#define halF __ieee754_expf_halF
#define ln2HI __ieee754_expf_ln2HI
#define ln2LO __ieee754_expf_ln2LO

f32 __ieee754_expf(f32 x) {
    f32 y, hi, lo, c, t;
    s32 k, xsb;
    u32 hx;
    GET_FLOAT_WORD(hx, x);
    xsb = (hx >> 31) & 1;
    hx &= 0x7fffffff;
    if (hx >= 0x42b17218) {
        if (hx > 0x7f800000)
            return x + x;
        if (hx == 0x7f800000)
            return (xsb == 0) ? x : 0.0f;
        if (x > 8.8721679688e+01f) return 1.0e+30f * 1.0e+30f;
        if (x < -1.0397208405e+02f) return 7.8886090522e-31f * 7.8886090522e-31f;
    }
    if (hx > 0x3eb17218) {
        if (hx < 0x3F851592) {
            hi = x - ln2HI[xsb]; lo = ln2LO[xsb]; k = 1 - xsb - xsb;
        } else {
            k = 1.4426950216e+00f * x + halF[xsb];
            t = k;
            hi = x - t * ln2HI[0];
            lo = t * ln2LO[0];
        }
        x = hi - lo;
    }
    else if (hx < 0x31800000) {
        if (1.0e+30f + x > 1.0f) return 1.0f + x;
    }
    else k = 0;
    t = x * x;
    c = x - t * (1.6666667163e-01f + t * (-2.7777778450e-03f + t * (6.6137559770e-05f + t * (-1.6533901999e-06f + t * 4.1381369442e-08f))));
    if (k == 0) return 1.0f - ((x * c) / (c - 2.0f) - x);
    else y = 1.0f - ((lo - (x * c) / (2.0f - c)) - hi);
    if (k >= -125) {
        u32 hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + (k << 23));
        return y;
    } else {
        u32 hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + ((k + 100) << 23));
        y *= 7.8886090522e-31f;
        return y;
    }
}
