/* Score 689: 1 instructions shorter than the disc. */
#include "common.h"

extern f32 func_00214760(f32 *a, f32 *b);
extern f32 func_00214870(f32 x);

/* step a point on the ground toward another; 1 when it is there */
s32 func_001C6CE8(f32 *pos, f32 *to, s32 step) {
    f32 v[4];
    f32 n;

    v[0] = to[0] - pos[0];
    v[1] = 0;
    v[3] = 0;
    v[2] = to[1] - pos[1];
    n = func_00214870(func_00214760(v, v));
    if (step < (*(f32 (**)(f32))0x101994)(func_00214760(v, v))) {
        pos[0] += v[0] * n * step;
        pos[1] += v[2] * n * step;
        return 0;
    }
    pos[0] += v[0];
    pos[1] += v[2];
    return 1;
}
