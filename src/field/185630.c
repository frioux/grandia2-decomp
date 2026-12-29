#include "common.h"

#include "field_vec.h"

/* turn a quarter turn about y */
void VecRotateQuarterDirF(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirF(f32 *v) {
    f32 s;

    s = InvSqrt(VuVecDot(v, v));
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}
