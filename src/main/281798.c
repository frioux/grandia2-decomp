#include "common.h"

typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern const f32 D_003FF0B8[];
f32 func_00281798(f32 x, f32 y) {
    s32 n, hx, hy, hz, ix, iy, sx, i;

    do {                                      ieee_float_shape_type gf_u;           gf_u.value = ( x);                     (hx) = gf_u.word;                  } while (0);
    do {                                      ieee_float_shape_type gf_u;           gf_u.value = ( y);                     (hy) = gf_u.word;                  } while (0);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    if (hy == 0 || (hx >= 0x7f800000) || (hy > 0x7f800000))
        return (x * y) / (x * y);
    if (hx < hy) return x;
    if (hx == hy)
        return D_003FF0B8[(u32)sx >> 31];

    if (hx < 0x00800000) {
        for (ix = -126, i = (hx << 8); i > 0; i <<= 1) ix -= 1;
    } else ix = (hx >> 23) - 127;

    if (hy < 0x00800000) {
        for (iy = -126, i = (hy << 8); i >= 0; i <<= 1) iy -= 1;
    } else iy = (hy >> 23) - 127;

    if (ix >= -126)
        hx = 0x00800000 | (0x007fffff & hx);
    else {
        n = -126 - ix;
        hx = hx << n;
    }
    if (iy >= -126)
        hy = 0x00800000 | (0x007fffff & hy);
    else {
        n = -126 - iy;
        hy = hy << n;
    }

    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        if (hz < 0) {
            hx = hx + hx;
        } else {
            if (hz == 0)
                return D_003FF0B8[(u32)sx >> 31];
            hx = hz + hz;
        }
    }
    hz = hx - hy;
    if (hz >= 0) {
        hx = hz;
    }

    if (hx == 0)
        return D_003FF0B8[(u32)sx >> 31];
    while (hx < 0x00800000) {
        hx = hx + hx;
        iy -= 1;
    }
    if (iy >= -126) {
        hx = ((hx - 0x00800000) | ((iy + 127) << 23));
        do {                                      ieee_float_shape_type sf_u;           sf_u.word = ( hx | sx);                      (x) = sf_u.value;                 } while (0);
    } else {
        n = -126 - iy;
        hx >>= n;
        do {                                      ieee_float_shape_type sf_u;           sf_u.word = ( hx | sx);                      (x) = sf_u.value;                 } while (0);
    }
    return x;
}
