#include "common.h"

extern f32 VuVecDot(f32 *a, f32 *b);
extern f32 InvSqrt(f32 x);

/* turns a vector a quarter of a turn about y */
void FieldVecTurnQuarterXZ(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void FieldVecNormalizeXYZ(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
