#include "common.h"
#include "field_vec.h"

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirMoveCmd(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirMoveCmd(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
