#include "common.h"

extern f32 func_0017DE10(f32 *, f32 *);
extern f32 func_0017DF20(f32);

void func_0017B5B8(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void func_0017B5D0(f32 *v) {
    f32 s = func_0017DF20(func_0017DE10(v, v));

    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void func_0017B628(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d++ = *a++ + *b++;
    d[0] = a[0] + b[0];
    d[1] = 1.0f;
}

void func_0017B678(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d++ = *a++ - *b++;
    d[0] = a[0] - b[0];
    d[1] = 1.0f;
}
