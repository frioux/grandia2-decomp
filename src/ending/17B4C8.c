#include "common.h"

void VecAddDirSnd(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ + *b++;
    *d++ = *a++ + *b++;
    d[0] = a[0] + b[0];
    d[1] = 0;
}

void VecSubDirSnd(f32 *d, f32 *a, f32 *b) {
    *d++ = *a++ - *b++;
    *d++ = *a++ - *b++;
    d[0] = a[0] - b[0];
    d[1] = 0;
}
