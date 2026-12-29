#include "common.h"
#include "field_matrix.h"






void VecSwapXWI(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}
