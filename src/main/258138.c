#include "common.h"

extern float sqrtf(float);

f32 func_00258138(f32 *a, f32 *b) {
    f32 x = a[0] - b[0];
    f32 y = a[1] - b[1];
    f32 z = a[2] - b[2];

    return sqrtf(x * x + y * y + z * z);
}
