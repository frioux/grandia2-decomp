#include "common.h"

void func_00178068(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d++ = *a++ + *b++;
    d[0] = a[0] + b[0];
    d[1] = 0;
}

void func_001780B0(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d++ = *a++ - *b++;
    d[0] = a[0] - b[0];
    d[1] = 0;
}
