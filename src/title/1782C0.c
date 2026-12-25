#include "common.h"

/* midpoint of two vectors */
void func_001782C0(f32 *dst, f32 *a, f32 *b) {
    *dst++ = (*a++ + *b++) * 0.5f;
    *dst++ = (*a++ + *b++) * 0.5f;
    dst[0] = (a[0] + b[0]) * 0.5f;
}

void func_00178318(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d = *a + *b;
    d[1] = a[1] + b[1];
}

void func_00178358(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d = *a - *b;
    d[1] = a[1] - b[1];
}

void func_00178398(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ * *b++;
    *d = *a * *b;
    d[1] = a[1] * b[1];
}

void func_001783D8(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}
