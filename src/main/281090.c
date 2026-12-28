#include "common.h"

f32 func_00281090(f32, f32);
f32 func_0027E2E0(f32);
f32 func_0027E748(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern const f32 D_003FF04C;
f32 func_00281090(f32 y, f32 x) {
    f32 z;
    s32 k, m, hx, hy, ix, iy;

    do {                                        ieee_float_shape_type gf_u;             gf_u.value = ( x);                       (hx) = gf_u.word;                    } while (0);
    ix = hx & 0x7fffffff;
    do {                                        ieee_float_shape_type gf_u;             gf_u.value = ( y);                       (hy) = gf_u.word;                    } while (0);
    iy = hy & 0x7fffffff;
    if (ix > 0x7f800000 || iy > 0x7f800000) {
        return x + y;
    }
    if (hx == 0x3f800000) {
        return func_0027E2E0(y);
    }
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    if (iy == 0) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return 3.1415925026e+00f + 1.0e-30f;
        case 3:
            return -3.1415925026e+00f - 1.0e-30f;
        }
    }
    if (ix == 0) {
        return (hy < 0) ? -1.5707963705e+00f - 1.0e-30f : 1.5707963705e+00f + 1.0e-30f;
    }
    if (ix == 0x7f800000) {
        if (iy == 0x7f800000) {
            switch (m) {
            case 0:
                return 7.8539818525e-01f + 1.0e-30f;
            case 1:
                return -7.8539818525e-01f - 1.0e-30f;
            case 2:
                return (f32)3.0 * 7.8539818525e-01f + 1.0e-30f;
            case 3:
                return (f32)-3.0 * 7.8539818525e-01f - 1.0e-30f;
            }
        } else {
            switch (m) {
            case 0:
                return 0.0f;
            case 1:
                return D_003FF04C;
            case 2:
                return 3.1415925026e+00f + 1.0e-30f;
            case 3:
                return -3.1415925026e+00f - 1.0e-30f;
            }
        }
    }
    if (iy == 0x7f800000) {
        return (hy < 0) ? -1.5707963705e+00f - 1.0e-30f : 1.5707963705e+00f + 1.0e-30f;
    }

    k = (iy - ix) >> 23;
    if (k > 60) {
        z = 1.5707963705e+00f + (f32)0.5 * 1.5099578832e-07f;
    } else if (hx < 0 && k < -60) {
        z = 0.0;
    } else {
        z = func_0027E2E0(func_0027E748(y / x));
    }
    switch (m) {
    case 0:
        return z;
    case 1: {
        u32 zh;
        do {                                        ieee_float_shape_type gf_u;             gf_u.value = ( z);                       (zh) = gf_u.word;                    } while (0);
        do {                                        ieee_float_shape_type sf_u;             sf_u.word = ( zh ^ 0x80000000);                        (z) = sf_u.value;                   } while (0);
    }
        return z;
    case 2:
        return 3.1415925026e+00f - (z - 1.5099578832e-07f);
    default:
        return (z - 1.5099578832e-07f) - 3.1415925026e+00f;
    }
}
