/*
 * The sound module's copy of the vector helpers (vec.c). A vector is three or four floats. The "Dir" forms also set
 * w to 0 and the "Point" forms set it to 1.
 */
#include "common.h"
#include "slots.h"

/* This file saw no prototypes: the results are taken as int and converted. */
extern s32 VuVecDot();
extern s32 InvSqrt();

/* the size in bytes that goes with a type number */
s32 TitleSndTypeSize(s16 *id) {
    if (*id == 0x29) {
        return 0x18;
    }
    if (*id == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 0.0f;
}

void VecSubDirSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 0.0f;
}

void VecScaleDirSnd(f32 *v, f32 scale) {
    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}

void VecCopyDirSnd(f32 *dst, f32 *src) {
    *dst++ = *src++;
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = 0.0f;
}

/* a quarter turn about Y */
void VecRotateQuarterDirSnd(f32 *v) {
    f32 x = v[0];
    f32 z = v[2];

    v[0] = -z;
    v[2] = x;
}

void VecNormalizeDirSnd(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst++ = *a++ + *b++;
    dst[0] = a[0] + b[0];
    dst[1] = 1.0f;
}

void VecSubPointSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst++ = *a++ - *b++;
    dst[0] = a[0] - b[0];
    dst[1] = 1.0f;
}

void VecSwapXWSnd(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleSnd(f32 *v, f32 scale) {
    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}

/* midpoint of two vectors */
void VecMidSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = (*a++ + *b++) * 0.5f;
    *dst++ = (*a++ + *b++) * 0.5f;
    dst[0] = (a[0] + b[0]) * 0.5f;
}

void VecAddSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ + *b++;
    *dst = *a + *b;
    dst[1] = a[1] + b[1];
}

void VecSubSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ - *b++;
    *dst = *a - *b;
    dst[1] = a[1] - b[1];
}

void VecMulSnd(f32 *dst, f32 *a, f32 *b) {
    *dst++ = *a++ * *b++;
    *dst = *a * *b;
    dst[1] = a[1] * b[1];
}

void VecScale3Snd(f32 *v, f32 scale) {
    *v++ *= scale;
    *v++ *= scale;
    *v *= scale;
}

void VecCopySnd(f32 *dst, f32 *src) {
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
}

void VecRotateQuarterSnd(f32 *v) {
    f32 x = v[0];
    f32 z = v[2];

    v[0] = -z;
    v[2] = x;
}

void VecNormalizeSnd(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossSnd(f32 *dst, f32 *a, f32 *b) {
    dst += 2;
    *dst-- = a[0] * b[1] - a[1] * b[0];
    *dst-- = a[2] * b[0] - a[0] * b[2];
    *dst = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotSnd(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* the nearest of the four axis directions on the ground plane, keeping y */
void VecSnapToAxisSnd(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 z = in[1];
    f32 y = *in;
    f32 length = x * x + z * z;
    f32 scale = InvSqrt(length);
    f32 angle;

    x *= scale;
    z *= scale;
    (*(void (**)(f32))sqrtfSlot)(length);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0.0f;
        *out++ = y;
        *out = -1.0f;
    } else if (angle < 2.3561945f) {
        if (x < 0.0f) {
            *out = -1.0f;
        } else {
            *out = 1.0f;
        }
        out++;
        *out++ = y;
        *out = 0.0f;
    } else {
        *out++ = 0.0f;
        *out++ = y;
        *out = 1.0f;
    }
}
