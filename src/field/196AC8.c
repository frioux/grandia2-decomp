#include "common.h"

#include "field_vec.h"

/* turn a quarter turn about y */
void VecRotateQuarterB(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeB(f32 *v) {
    f32 s;

    s = InvSqrt(VuVecDot(v, v));
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void VecCrossB(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}
