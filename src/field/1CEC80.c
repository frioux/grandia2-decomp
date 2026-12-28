#include "common.h"

extern f32 func_00214870(f32 x);

/* the heading (0x10000 a turn) of a direction on the ground */
s32 FldDirXZToAngle(f32 x, f32 z) {
    f32 n = func_00214870(x * x + z * z);

    z *= n;
    x *= n;
    if (z > 1.0f) {
        z = 1.0f;
    }
    if (z < -1.0f) {
        z = -1.0f;
    }
    if (x > 0.0f) {
        return -(s32)((*(f32 (**)(f32))0x101904)(-z) * 65536.0 / 6.283184);
    }
    return (*(f32 (**)(f32))0x101904)(-z) * 65536.0 / 6.283184;
}
