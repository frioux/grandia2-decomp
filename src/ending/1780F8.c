#include "common.h"

void func_001780F8(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void func_00178128(f32 *d, f32 *a) {
    *d++ = *a++;
    *d++ = *a++;
    d[0] = a[0];
    d[1] = 0;
}
