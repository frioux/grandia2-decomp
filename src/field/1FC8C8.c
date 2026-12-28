#include "common.h"
#include "field_vec.h"

/* Turns the vector a quarter turn in the ground plane. */
void VecPerpendicularDirBattle(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirBattle(f32 *v) {
    f32 scale = func_00214870(func_00214760(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}
