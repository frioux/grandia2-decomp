#include "common.h"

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

void func_001782C0(f32 *d, f32 *a, f32 *b) {
    *d++ = (*a++ + *b++) * 0.5f;
    *d = (*a + *b) * 0.5f;
    d[1] = (a[1] + b[1]) * 0.5f;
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

void func_00178408(f32 *d, f32 *a) {
    *d++ = *a++;
    *d = *a;
    d[1] = a[1];
}
