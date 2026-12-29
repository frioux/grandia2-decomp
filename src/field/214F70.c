#include "common.h"

extern void MtxTransformFull(f32 *, f32 *);
extern f32 gViewRadiusScaleX;
extern f32 gViewSlopeX;
extern f32 gViewRadiusScaleY;
extern f32 gViewSlopeY;
extern f32 gViewFarZ;
extern f32 gViewNearZ;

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
    if (gViewSlopeX * z + radius * gViewRadiusScaleX < ax) {
        return 0;
    }
    if (gViewSlopeY * z + radius * gViewRadiusScaleY < ay) {
        return 0;
    }
    if (gViewFarZ < z - radius) {
        return 0;
    }
    if (z + radius < gViewNearZ) {
        return 0;
    }
    return 1;
}
