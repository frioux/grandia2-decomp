/*
 * The vector helpers many of the field's source files begin with. Each file has
 * its own copy in the program, as if the functions were static ones of a header;
 * including this gives a file its copy. To keep the copies' symbols apart, a
 * file names its own first:
 *
 *     #define VEC_SUFFIX Fog
 *     #include "field_vec_funcs.h"
 *
 * after which VecAdd is the function VecAddFog.
 *
 * A direction (Dir) has w = 0 and a point w = 1; the others are three floats.
 */
#ifndef VEC_SUFFIX
#error "define VEC_SUFFIX, the name of this file's copies"
#endif

#include "field_vec.h"

#define VEC_PASTE_2(a, b) a##b
#define VEC_PASTE(a, b) VEC_PASTE_2(a, b)
#define VEC_NAME(name) VEC_PASTE(name, VEC_SUFFIX)

#define TypeSize VEC_PASTE(VEC_SUFFIX, TypeSize)
#define VecAddDir VEC_NAME(VecAddDir)
#define VecSubDir VEC_NAME(VecSubDir)
#define VecScaleDir VEC_NAME(VecScaleDir)
#define VecCopyDir VEC_NAME(VecCopyDir)
#define VecRotateQuarterDir VEC_NAME(VecRotateQuarterDir)
#define VecNormalizeDir VEC_NAME(VecNormalizeDir)
#define VecAddPoint VEC_NAME(VecAddPoint)
#define VecSubPoint VEC_NAME(VecSubPoint)
#define VecSwapXW VEC_NAME(VecSwapXW)
#define VecScale VEC_NAME(VecScale)
#define VecMid VEC_NAME(VecMid)
#define VecAdd VEC_NAME(VecAdd)
#define VecSub VEC_NAME(VecSub)
#define VecMul VEC_NAME(VecMul)
#define VecScale3 VEC_NAME(VecScale3)
#define VecCopy VEC_NAME(VecCopy)
#define VecRotateQuarter VEC_NAME(VecRotateQuarter)
#define VecNormalize VEC_NAME(VecNormalize)
#define VecCross VEC_NAME(VecCross)
#define VecDot VEC_NAME(VecDot)
#define VecSnapToAxis VEC_NAME(VecSnapToAxis)

/* the bytes in a vertex of the two formats chunks of types 0x29 and 0x2A have;
 * nothing calls it */
s32 TypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDir(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
    *r = 0;
}

void VecSubDir(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
    *r = 0;
}

void VecScaleDir(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v++ *= s;
}

void VecCopyDir(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = *a++;
    *r++ = *a++;
    *r = 0;
}

/* turns a direction a quarter of a turn about y */
void VecRotateQuarterDir(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDir(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPoint(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
    *r = 1.0f;
}

void VecSubPoint(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
    *r = 1.0f;
}

/* VecRotateQuarterDir with w where it should have z */
void VecSwapXW(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScale(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v++ *= s;
}

void VecMid(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    *r++ = (*a++ + *b++) * 0.5f;
    *r++ = (*a++ + *b++) * 0.5f;
}

void VecAdd(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
    *r++ = *a++ + *b++;
}

void VecSub(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
    *r++ = *a++ - *b++;
}

void VecMul(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    *r++ = *a++ * *b++;
    *r++ = *a++ * *b++;
}

void VecScale3(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v++ *= s;
}

void VecCopy(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = *a++;
    *r++ = *a++;
}

void VecRotateQuarter(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalize(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* from z to x */
void VecCross(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r-- = a[1] * b[2] - a[2] * b[1];
}

f32 VecDot(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxis(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = *in++;
    f32 z = *in++;
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) { /* 45 degrees */
        *out++ = 0;
        *out++ = y;
        *out++ = -1.0f;
    } else if (angle < 2.3561946f) { /* 135 degrees */
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        *out++ = y;
        *out++ = 0;
    } else {
        *out++ = 0;
        *out++ = y;
        *out++ = 1.0f;
    }
}
