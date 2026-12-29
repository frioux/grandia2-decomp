#include "common.h"

extern f32 VuVecDot(f32 *, f32 *);
extern f32 InvSqrt(f32);

void VecCopyTitle(f32 *dst, f32 *src) {
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
}

void VecRotateQuarterTitle(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeTitle(f32 *v) {
    f32 s = InvSqrt(VuVecDot(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecCrossTitle(f32 *d, f32 *a, f32 *b) {
    d += 2;
    *d-- = a[0] * b[1] - a[1] * b[0];
    *d-- = a[2] * b[0] - a[0] * b[2];
    *d = a[1] * b[2] - a[2] * b[1];
}
