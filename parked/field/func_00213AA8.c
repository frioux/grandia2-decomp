/* score 830 - 1 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

extern s8 D_002397FE;
extern f32 D_0023AEFC;
extern s32 D_0023AED4;

void func_00213AA8(u8 *arg0) {
    f32 step;
    f32 v;

    if (D_002397FE == 1) {
        step = 0.3f / D_0023AEFC;
        if (D_0023AED4 == 1) {
            v = *(f32 *)(arg0 + 0x5C) - step;
            if (v < 0.8f) {
                v = 0.8f;
            }
        } else {
            v = *(f32 *)(arg0 + 0x5C) + step;
            if (v > 1.0f) {
                v = 1.0f;
            }
        }
        *(f32 *)(arg0 + 0x5C) = v;
    }
}
