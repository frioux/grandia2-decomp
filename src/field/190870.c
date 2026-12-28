#include "common.h"

extern f32 func_00214760();
extern f32 func_00214870(f32);

void VecRotateQuarterDirH(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirH(f32 *v) {
    f32 scale = func_00214870(func_00214760(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
