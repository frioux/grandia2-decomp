#include "common.h"

extern f32 VuVecDot();
extern f32 InvSqrt(f32);

void VecRotateQuarterDirF(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirF(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
