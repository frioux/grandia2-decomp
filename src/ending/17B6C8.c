#include "common.h"

void func_0017B6C8(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void func_0017B6F0(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_0017B720(f32 *d, f32 *a, f32 *b) {
    *d++ = (*a++ + *b++) * 0.5f;
    *d = (*a + *b) * 0.5f;
    d[1] = (a[1] + b[1]) * 0.5f;
}

void func_0017B778(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d = *a + *b;
    d[1] = a[1] + b[1];
}

void func_0017B7B8(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d = *a - *b;
    d[1] = a[1] - b[1];
}

void func_0017B7F8(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ * *b++;
    *d = *a * *b;
    d[1] = a[1] * b[1];
}

void func_0017B838(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_0017B868(f32 *d, f32 *a) {
    *d++ = *a++;
    *d = *a;
    d[1] = a[1];
}
