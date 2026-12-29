#include "common.h"

f32 FieldVecDot(f32 *a, f32 *b); /* dot product */
f32 FieldInvSqrt(f32 x);  /* 1 / sqrt */





void func_001F8700(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}
