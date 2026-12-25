#include "common.h"

/* Vector helpers. A vector is three floats; the four-float forms also set w. */

extern f32 func_00185E88(f32 *a, f32 *b);
extern f32 func_00185F48(f32 x);

s32 func_00178040(s16 *type) {
    if (*type == 0x29) {
        return 0x18;
    }
    if (*type == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void func_00178068(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 0.0f;
}

void func_001780B0(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 0.0f;
}

void func_001780F8(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_00178128(f32 *dst, f32 *src) {
    *dst++ = *src++;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = 0.0f;
}

void func_00178158(f32 *v) {
    f32 x = v[0];
    f32 z = v[2];

    v[0] = -z;
    v[2] = x;
}

void func_00178170(f32 *v) {
    f32 s = func_00185F48(func_00185E88(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void func_001781C8(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 1.0f;
}

void func_00178218(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 1.0f;
}

void func_00178268(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void func_00178290(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
