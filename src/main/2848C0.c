/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma cc 991111-01

f32 __kernel_tanf(f32, f32, int);
f32 func_0027E748(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern const f32 __kernel_tanf_T[];
#define one ((f32)1.0000000000e+00)
#define pio4 ((f32)7.8539812565e-01)
#define pio4lo ((f32)3.7748947079e-08)
#define T __kernel_tanf_T
f32 __kernel_tanf(f32 x, f32 y, int iy) {
    f32 z, r, v, w, s;
    s32 ix, hx;
    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (hx) = gf_u.word; } while (0);
    ix = hx & 0x7fffffff;
    if (ix < 0x31800000) {
        if ((int)x == 0) {
            if ((ix | (iy + 1)) == 0) return one / func_0027E748(x);
            else return (iy == 1) ? x : -one / x;
        }
    }
    if (ix >= 0x3f2ca140) {
        if (hx < 0) { x = -x; y = -y; }
        z = pio4 - x;
        w = pio4lo - y;
        x = z + w;
        y = 0.0;
    }
    z = x * x;
    w = z * z;
    r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
    v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += T[0] * s;
    w = x + r;
    if (ix >= 0x3f2ca140) {
        v = (f32)iy;
        return (f32)(1 - ((hx >> 30) & 2)) * (v - (f32)2.0 * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1) return w;
    else {
        f32 a, t;
        s32 i;
        z = w;
        do { ieee_float_shape_type gf_u; gf_u.value = ( z); (i) = gf_u.word; } while (0);
        do { ieee_float_shape_type sf_u; sf_u.word = ( i & 0xfffff000); (z) = sf_u.value; } while (0);
        v = r - (z - x);
        t = a = -(f32)1.0 / w;
        do { ieee_float_shape_type gf_u; gf_u.value = ( t); (i) = gf_u.word; } while (0);
        do { ieee_float_shape_type sf_u; sf_u.word = ( i & 0xfffff000); (t) = sf_u.value; } while (0);
        s = (f32)1.0 + t * z;
        return t + a * (s + t * v);
    }
}
