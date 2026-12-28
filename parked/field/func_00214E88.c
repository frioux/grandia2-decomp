/* score 95 - near miss, registers or instruction order differ */
#include "common.h"

extern void MtxTransformInPlace(f32 *);

s32 func_00214E88(f32 x, f32 y, f32 z, f32 base, f32 spreadX, f32 slopeX, f32 spreadY, f32 slopeY) {
    f32 v[4];
    f32 side;
    f32 height;
    v[0] = x;
    v[1] = y;
    v[3] = 1.0f;
    v[2] = z;
    MtxTransformInPlace(v);
    side = v[0];
    height = slopeX * base;
    if (side < 0.0f) {
        side = -side;
    }
    v[0] = side;
    if ((height + (z * spreadX)) < side) {
        if (1) {
            return 0;
        }
    }
    height = v[1];
    side = base * slopeY;
    if (height < 0.0f) {
        height = -height;
    }
    v[1] = height;
    if ((side + (z * spreadY)) < height) {
        return 0;
    }
    return 1;
}
