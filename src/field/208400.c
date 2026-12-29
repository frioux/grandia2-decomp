#include "common.h"

extern f32 FieldVecDot(f32 *a, f32 *b);
extern f32 FieldInvSqrt(f32 x);

/* turns a vector a quarter of a turn about y */
void FieldVecTurnQuarter(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void FieldVecNormalize(f32 *v) {
    f32 scale = FieldInvSqrt(FieldVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
