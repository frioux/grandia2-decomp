#include "common.h"

f32 FieldVecDot(f32 *a, f32 *b); /* dot product */
f32 FieldInvSqrt(f32 x);  /* 1 / sqrt */




void func_001856F0(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}
