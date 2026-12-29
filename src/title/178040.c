#include "common.h"

/* Vector helpers. A vector is three floats; the four-float forms also set w. */

extern f32 VuVecDot(f32 *a, f32 *b);
extern f32 InvSqrt(f32 x);

s32 func_00178040(s16 *type) {
    if (*type == 0x29) {
        return 0x18;
    }
    if (*type == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirTitle(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 0.0f;
}

void VecSubDirTitle(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 0.0f;
}

void VecScaleDirTitle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirTitle(f32 *dst, f32 *src) {
    *dst++ = *src++;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = 0.0f;
}

void VecRotateQuarterDirTitle(f32 *v) {
    f32 x = v[0];
    f32 z = v[2];

    v[0] = -z;
    v[2] = x;
}

void VecNormalizeDirTitle(f32 *v) {
    f32 s = InvSqrt(VuVecDot(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecAddPointTitle(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 1.0f;
}

void VecSubPointTitle(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 1.0f;
}

void VecSwapXWTitle(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleTitle(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
