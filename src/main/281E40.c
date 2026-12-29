/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma nobuiltin
#pragma cc 991111-01

f32 __ieee754_powf(f32, f32);
f32 __ieee754_sqrtf(f32);
f32 func_0027E748(f32);
f32 scalbnf(f32, s32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern const f32 __powf_bp[];
extern const f32 __powf_dp_h[];
extern const f32 __powf_dp_l[];
extern const f32 __powf_inf;
f32 __ieee754_powf(f32 x, f32 y) {
    f32 z, ax, z_h, z_l, p_h, p_l;
    f32 y1, t1, t2, r, s, t, u, v, w;
    s32 i, j, k, yisint, n;
    s32 hx, hy, ix, iy, is;
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( x);                  (hx) = gf_u.word;               } while (0);
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( y);                  (hy) = gf_u.word;               } while (0);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;
    if (iy == 0) return ((f32)1.0);
    if (ix > 0x7f800000 || iy > 0x7f800000) return x + y;
    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x4b800000) yisint = 2;
        else if (iy >= 0x3f800000) {
            k = (iy >> 23) - 0x7f;
            j = iy >> (23 - k);
            if ((j << (23 - k)) == iy) yisint = 2 - (j & 1);
        }
    }
    if (iy == 0x7f800000) {
        if (ix == 0x3f800000)
            return y - y;
        else if (ix > 0x3f800000)
            return (hy >= 0) ? y : ((f32)0.0);
        else
            return (hy < 0) ? -y : ((f32)0.0);
    }
    if (iy == 0x3f800000) {
        if (hy < 0) return ((f32)1.0) / x;
        else return x;
    }
    if (hy == 0x40000000) return x * x;
    if (hy == 0x3f000000) {
        if (hx >= 0) return __ieee754_sqrtf(x);
    }
    ax = func_0027E748(x);
    if (ix == 0x7f800000 || ix == 0 || ix == 0x3f800000) {
        z = ax;
        if (hy < 0) z = ((f32)1.0) / z;
        if (hx < 0) {
            if (((ix - 0x3f800000) | yisint) == 0) {
                z = (z - z) / (z - z);
            } else if (yisint == 1)
                z = -z;
        }
        return z;
    }
    if (((((u32)hx >> 31) - 1) | yisint) == 0) return (x - x) / (x - x);
    if (iy > 0x4d000000) {
        if (ix < 0x3f7ffff8) return (hy < 0) ? __powf_inf : ((f32)1.0e-30) * ((f32)1.0e-30);
        if (ix > 0x3f800007) return (hy > 0) ? __powf_inf : ((f32)1.0e-30) * ((f32)1.0e-30);
        t = x - 1;
        w = (t * t) * ((f32)0.5 - t * ((f32)0.333333333333 - t * (f32)0.25));
        u = ((f32)1.4426879883e+00) * t;
        v = t * ((f32)7.0526075433e-06) - w * ((f32)1.4426950216e+00);
        t1 = u + v;
        do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( t1);                  (is) = gf_u.word;               } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (t1) = sf_u.value;              } while (0);
        t2 = v - (t1 - u);
    } else {
        f32 s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00800000) {
            ax *= ((f32)16777216.0);
            n -= 24;
            do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( ax);                  (ix) = gf_u.word;               } while (0);
        }
        n += ((ix) >> 23) - 0x7f;
        j = ix & 0x007fffff;
        ix = j | 0x3f800000;
        if (j <= 0x1cc471) k = 0;
        else if (j < 0x5db3d7) k = 1;
        else {
            k = 0;
            n += 1;
            ix -= 0x00800000;
        }
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( ix);                   (ax) = sf_u.value;              } while (0);
        u = ax - __powf_bp[k];
        v = ((f32)1.0) / (ax + __powf_bp[k]);
        s = u * v;
        s_h = s;
        do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( s_h);                  (is) = gf_u.word;               } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (s_h) = sf_u.value;              } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( ((ix >> 1) | 0x20000000) + 0x0040000 + (k << 21));                   (t_h) = sf_u.value;              } while (0);
        t_l = ax - (t_h - __powf_bp[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (((f32)6.0000002384e-01) + s2 * (((f32)4.2857143283e-01) + s2 * (((f32)3.3333334327e-01) + s2 * (((f32)2.7272811532e-01) + s2 * (((f32)2.3066075146e-01) + s2 * ((f32)2.0697501302e-01))))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        t_h = (f32)3.0 + s2 + r;
        do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( t_h);                  (is) = gf_u.word;               } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (t_h) = sf_u.value;              } while (0);
        t_l = r - ((t_h - (f32)3.0) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( p_h);                  (is) = gf_u.word;               } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (p_h) = sf_u.value;              } while (0);
        p_l = v - (p_h - u);
        z_h = ((f32)9.6179199219e-01) * p_h;
        z_l = ((f32)4.7017383622e-06) * p_h + p_l * ((f32)9.6179670095e-01) + __powf_dp_l[k];
        t = (f32)n;
        t1 = (((z_h + z_l) + __powf_dp_h[k]) + t);
        do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( t1);                  (is) = gf_u.word;               } while (0);
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (t1) = sf_u.value;              } while (0);
        t2 = z_l - (((t1 - t) - __powf_dp_h[k]) - z_h);
    }
    s = ((f32)1.0);
    if (((((u32)hx >> 31) - 1) | (yisint - 1)) == 0)
        s = -((f32)1.0);
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( y);                  (is) = gf_u.word;               } while (0);
    do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (y1) = sf_u.value;              } while (0);
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( z);                  (j) = gf_u.word;               } while (0);
    if (j > 0x43000000)
        return s * ((f32)1.0e30) * ((f32)1.0e30);
    else if (j == 0x43000000) {
        if (p_l + ((f32)4.2995665694e-08) > z - p_h) return s * ((f32)1.0e30) * ((f32)1.0e30);
    } else if ((j & 0x7fffffff) > 0x43160000)
        return s * ((f32)1.0e-30) * ((f32)1.0e-30);
    else if ((u32)j == 0xc3160000) {
        if (p_l <= z - p_h) return s * ((f32)1.0e-30) * ((f32)1.0e-30);
    }
    i = j & 0x7fffffff;
    k = (i >> 23) - 0x7f;
    n = 0;
    if (i > 0x3f000000) {
        n = j + (0x00800000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 23) - 0x7f;
        do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( n & ~(0x007fffff >> k));                   (t) = sf_u.value;              } while (0);
        n = ((n & 0x007fffff) | 0x00800000) >> (23 - k);
        if (j < 0) n = -n;
        p_h -= t;
    }
    t = p_l + p_h;
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( t);                  (is) = gf_u.word;               } while (0);
    do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( is & 0xfffff000);                   (t) = sf_u.value;              } while (0);
    u = t * ((f32)6.93145752e-01);
    v = (p_l - (t - p_h)) * ((f32)6.9314718246e-01) + t * ((f32)1.42860654e-06);
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (((f32)1.6666667163e-01) + t * (((f32)-2.7777778450e-03) + t * (((f32)6.6137559770e-05) + t * (((f32)-1.6533901999e-06) + t * ((f32)4.1381369442e-08)))));
    r = (z * t1) / (t1 - ((f32)2.0)) - (w + z * w);
    z = ((f32)1.0) - (r - z);
    do {                                   ieee_float_shape_type gf_u;         gf_u.value = ( z);                  (j) = gf_u.word;               } while (0);
    j += (n << 23);
    if ((j >> 23) <= 0) z = scalbnf(z, n);
    else do {                                   ieee_float_shape_type sf_u;         sf_u.word = ( j);                   (z) = sf_u.value;              } while (0);
    return s * z;
}
