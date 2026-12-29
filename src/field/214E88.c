#include "common.h"

extern void MtxTransformInPlace(f32 *);

s32 ViewPointInFrustum(f32 x, f32 y, f32 z, f32 base, f32 spreadX, f32 slopeX, f32 spreadY, f32 slopeY) {
    f32 v[4];
    f32 side;
    f32 height;
    f32 limit;
    v[0] = x;
    v[1] = y;
    v[3] = 1.0f;
    v[2] = z;
    MtxTransformInPlace(v);
    side = v[0];
    height = base * slopeX;
    if (side < 0.0f) {
        side = -side;
    }
    v[0] = side;
    height += z * spreadX;
    if (height < side) {
        return 0;
    }
    side = v[1];
    limit = base * slopeY;
    if (side < 0.0f) {
        side = -side;
    }
    v[1] = side;
    limit += z * spreadY;
    if (limit < side) {
        return 0;
    }
    return 1;
}
