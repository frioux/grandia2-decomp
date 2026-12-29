#include "common.h"

extern void MtxTransformFull(f32 *, f32 *);
extern f32 D_00249400;
extern f32 D_00249404;
extern f32 D_00249408;
extern f32 D_0024940C;
extern f32 D_00249410;
extern f32 D_00249414;

s32 ViewRadiusVisible(f32 *pos, f32 radius) {
    f32 v[4];
    f32 z;
    f32 ax;
    f32 ay;

    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    v[3] = 1.0f;
    MtxTransformFull(v, v);
    z = v[2];
    ax = __builtin_fabsf(v[0]);
    ay = __builtin_fabsf(v[1]);
    if (z + radius < 0.0f) {
        return 0;
    }
    if (D_00249404 * z + radius * D_00249400 < ax) {
        return 0;
    }
    if (D_0024940C * z + radius * D_00249408 < ay) {
        return 0;
    }
    if (D_00249410 < z - radius) {
        return 0;
    }
    if (z + radius < D_00249414) {
        return 0;
    }
    return 1;
}
