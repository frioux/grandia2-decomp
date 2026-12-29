#include "common.h"

f32 VuVecDot(f32 *a, f32 *b); /* dot product */
f32 InvSqrt(f32 x);  /* 1 / sqrt */





void FieldVecTurnQuarterDir(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}
