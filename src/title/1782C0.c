#include "common.h"

/* midpoint of two vectors */
void VecMidTitle(f32 *dst, f32 *a, f32 *b) {
    *dst++ = (*a++ + *b++) * 0.5f;
    *dst++ = (*a++ + *b++) * 0.5f;
    dst[0] = (a[0] + b[0]) * 0.5f;
}

void VecAddTitle(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d = *a + *b;
    d[1] = a[1] + b[1];
}

void VecSubTitle(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d = *a - *b;
    d[1] = a[1] - b[1];
}

void VecMulTitle(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ * *b++;
    *d = *a * *b;
    d[1] = a[1] * b[1];
}

void VecScale3Title(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
