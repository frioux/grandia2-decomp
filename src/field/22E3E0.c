#include "common.h"

f32 VuVecDot(f32 *a, f32 *b); /* dot product */
f32 InvSqrt(f32 x);  /* 1 / sqrt */




void VecSubPointMiniGameDraw(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}
