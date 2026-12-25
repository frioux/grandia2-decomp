#include "common.h"

extern f32 D_002E7668[];

f32 func_00258588(f32 x, f32 y, f32 z) {
    f32 *m = D_002E7668;

    return (m[2] * x + m[6] * y + m[10] * z + m[14]) / (m[3] * x + m[7] * y + m[11] * z + m[15]);
}
