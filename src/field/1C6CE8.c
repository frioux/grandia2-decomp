#include "common.h"
#include "field_matrix.h"
#include "slots.h"


/* step a point on the ground toward another; 1 when it is there */
s32 AreaMapStepToward(f32 *pos, f32 *to, s32 step) {
    f32 v[4];
    f32 n;

    v[0] = to[0] - pos[0];
    v[1] = 0;
    v[3] = 0;
    v[2] = to[1] - pos[1];
    n = InvSqrt(VuVecDot(v, v));
    if (sqrtf(VuVecDot(v, v)) > step) {
        pos[0] += v[0] * n * step;
        pos[1] += v[2] * n * step;
        return 0;
    }
    pos[0] += v[0];
    pos[1] += v[2];
    return 1;
}
