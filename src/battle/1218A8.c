#include "common.h"

extern f32 D_001655E8[];
extern f32 D_00164B60[];

void func_001218A8(f32 x, f32 y, f32 z, f32 w, f32 t) {
    f32 *v = D_00164B60;

    *v++ = x * t + D_001655E8[0] * (1.0f - t);
    *v++ = y * t + D_001655E8[1] * (1.0f - t);
    *v++ = z * t + D_001655E8[2] * (1.0f - t);
    *v = w * t + D_001655E8[3] * (1.0f - t);
}
