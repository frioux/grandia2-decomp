#include "common.h"

void func_00183160(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d++ = *a++ + *b++;
    d[0] = a[0] + b[0];
    d[1] = 1.0f;
}

void func_001831B0(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d++ = *a++ - *b++;
    d[0] = a[0] - b[0];
    d[1] = 1.0f;
}
