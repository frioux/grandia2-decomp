#include "common.h"

void func_00183440(f32 *d, f32 *a, f32 *b) {
    d += 2;
    *d-- = a[0] * b[1] - a[1] * b[0];
    *d-- = a[2] * b[0] - a[0] * b[2];
    *d = a[1] * b[2] - a[2] * b[1];
}
