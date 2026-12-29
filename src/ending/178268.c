#include "common.h"

void VecSwapXWEnding(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void VecScaleEnding(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = (*a++ + *b++) * 0.5f;
    *d = (*a + *b) * 0.5f;
    d[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d = *a + *b;
    d[1] = a[1] + b[1];
}

void VecSubEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d = *a - *b;
    d[1] = a[1] - b[1];
}

void VecMulEnding(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ * *b++;
    *d = *a * *b;
    d[1] = a[1] * b[1];
}

void VecScale3Ending(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyEnding(f32 *d, f32 *a) {
    *d++ = *a++;
    *d = *a;
    d[1] = a[1];
}
