/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

s32 __ieee754_rem_pio2f(f32, f32 *);
s32 __kernel_rem_pio2f(f32 *, f32 *, s32, s32, s32, const s32 *);
f32 func_0027E748(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern const s32 two_over_pi_f[];
extern const s32 npio2_hw_f[];
s32 __ieee754_rem_pio2f(f32 x, f32 *y) {
    f32 z, w, t, r, fn;
    f32 tx[3];
    s32 i, j, n, ix, hx;
    int e0, nx;

    do { ieee_float_shape_type gf_u; gf_u.value = ( x); (hx) = gf_u.word; } while (0);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4016cbe4) {
        if (hx > 0) {
            z = x - 1.5707855225e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - (1.0804334124e-05f);
                y[1] = (z - y[0]) - (1.0804334124e-05f);
            } else {
                z -= (1.0804273188e-05f);
                y[0] = z - (6.0770999344e-11f);
                y[1] = (z - y[0]) - (6.0770999344e-11f);
            }
            return 1;
        } else {
            z = x + 1.5707855225e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z + (1.0804334124e-05f);
                y[1] = (z - y[0]) + (1.0804334124e-05f);
            } else {
                z += (1.0804273188e-05f);
                y[0] = z + (6.0770999344e-11f);
                y[1] = (z - y[0]) + (6.0770999344e-11f);
            }
            return -1;
        }
    }
    if (ix <= 0x43490f80) {
        t = func_0027E748(x);
        n = (s32)(t * (6.3661980629e-01f) + (5.0000000000e-01f));
        fn = (f32)n;
        r = t - fn * 1.5707855225e+00f;
        w = fn * (1.0804334124e-05f);
        if (n < 32 && (ix & 0xffffff00) != npio2_hw_f[n - 1]) {
            y[0] = r - w;
        } else {
            u32 high;
            j = ix >> 23;
            y[0] = r - w;
            do { ieee_float_shape_type gf_u; gf_u.value = ( y[0]); (high) = gf_u.word; } while (0);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * (1.0804273188e-05f);
                r = t - w;
                w = fn * (6.0770999344e-11f) - ((t - r) - w);
                y[0] = r - w;
                do { ieee_float_shape_type gf_u; gf_u.value = ( y[0]); (high) = gf_u.word; } while (0);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * (6.0770943833e-11f);
                    r = t - w;
                    w = fn * (6.1232342629e-17f) - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }
    if (ix >= 0x7f800000) {
        y[0] = y[1] = x - x;
        return 0;
    }
    e0 = (int)((ix >> 23) - 134);
    do { ieee_float_shape_type sf_u; sf_u.word = ( ix - ((s32)(e0 << 23))); (z) = sf_u.value; } while (0);
    for (i = 0; i < 2; i++) {
        tx[i] = (f32)((s32)(z));
        z = (z - tx[i]) * 2.5600000000e+02f;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == 0.0000000000e+00f) nx--;
    n = __kernel_rem_pio2f(tx, y, e0, nx, 2, two_over_pi_f);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
