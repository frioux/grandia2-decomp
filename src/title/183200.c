#include "common.h"

void func_00183200(f32 *v) {
    s32 x = v[0];

    v[0] = -v[3];
    v[3] = x;
}

void func_00183228(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_00183258(f32 *d, f32 *a, f32 *b) {
    *d++ = (*a++ + *b++) * 0.5f;
    *d = (*a + *b) * 0.5f;
    d[1] = (a[1] + b[1]) * 0.5f;
}

void func_001832B0(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d = *a + *b;
    d[1] = a[1] + b[1];
}

void func_001832F0(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d = *a - *b;
    d[1] = a[1] - b[1];
}

void func_00183330(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ * *b++;
    *d = *a * *b;
    d[1] = a[1] * b[1];
}

void func_00183370(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_001833A0(f32 *d, f32 *a) {
    *d++ = *a++;
    *d = *a;
    d[1] = a[1];
}
