/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"
#pragma nobuiltin
#pragma cc 991111-01

f32 atanf(f32);
f32 func_0027E748(f32);
typedef union {
    f32 value;
    u32 word;
} ieee_float_shape_type;
extern f32 D_003FEC10[];
extern f32 D_003FEC20[];
extern f32 D_003FEC30[];
f32 atanf(f32 x) {
    f32 w, s1, s2, z;
    s32 ix, hx, id;
    do {                                      ieee_float_shape_type gf_u;           gf_u.value = ( x);                     (hx) = gf_u.word;                  } while (0);
    ix = hx & 0x7fffffff;
    if (ix >= 0x50800000) {
        if (ix > 0x7f800000)
            return x + x;
        if (hx > 0)
            return D_003FEC10[3] + D_003FEC20[3];
        else
            return -D_003FEC10[3] - D_003FEC20[3];
    }
    if (ix < 0x3ee00000) {
        if (ix < 0x31000000) {
            if (1.0e30f + x > 1.0f)
                return x;
        }
        id = -1;
    } else {
        x = func_0027E748(x);
        if (ix < 0x3f980000) {
            if (ix < 0x3f300000) {
                id = 0;
                x = (2.0f * x - 1.0f) / (2.0f + x);
            } else {
                id = 1;
                x = (x - 1.0f) / (x + 1.0f);
            }
        } else {
            if (ix < 0x401c0000) {
                id = 2;
                x = (x - 1.5f) / (1.0f + 1.5f * x);
            } else {
                id = 3;
                x = -1.0f / x;
            }
        }
    }
    z = x * x;
    w = z * z;
    s1 = z * (D_003FEC30[0] + w * (D_003FEC30[2] + w * (D_003FEC30[4] + w * (D_003FEC30[6] + w * (D_003FEC30[8] + w * D_003FEC30[10])))));
    s2 = w * (D_003FEC30[1] + w * (D_003FEC30[3] + w * (D_003FEC30[5] + w * (D_003FEC30[7] + w * D_003FEC30[9]))));
    if (id < 0)
        return x - x * (s1 + s2);
    else {
        z = D_003FEC10[id] - ((x * (s1 + s2) - D_003FEC20[id]) - x);
        return (hx < 0) ? -z : z;
    }
}
