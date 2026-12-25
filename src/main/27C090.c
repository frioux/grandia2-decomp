#include "common.h"
/* G: 8 */
extern f32 D_00401708;
extern f32 D_0040170C;
extern f32 D_00401710;
extern f32 func_0027E2E0(f32);

/* Direction of (x, z) in 1/256 turns. */
u8 sdAngle(f32 x, f32 z) {
    f32 angle;

    if (z == 0.0f) {
        z = D_00401708;
    }
    angle = func_0027E2E0(-x / z);
    if (z < 0.0f) {
        angle += D_0040170C;
    }
    return (s32)(angle * 128.0f / D_00401710);
}
