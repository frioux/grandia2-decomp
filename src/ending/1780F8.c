#include "common.h"

void VecScaleDirEnding(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirEnding(f32 *d, f32 *a) {
    *d++ = *a++;
    *d++ = *a++;
    d[0] = a[0];
    d[1] = 0;
}
