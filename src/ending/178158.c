#include "common.h"

extern f32 VuVecDot(f32 *, f32 *);
extern f32 InvSqrt(f32);

void VecRotateQuarterDirEnding(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeDirEnding(f32 *v) {
    f32 s = InvSqrt(VuVecDot(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecAddPointEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d++ = *a++ + *b++;
    d[0] = a[0] + b[0];
    d[1] = 1.0f;
}

void VecSubPointEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d++ = *a++ - *b++;
    d[0] = a[0] - b[0];
    d[1] = 1.0f;
}
