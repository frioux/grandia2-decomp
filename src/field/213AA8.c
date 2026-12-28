#include "common.h"

extern s8 D_002397FE;
extern f32 D_0023AEFC;
extern s32 D_0023AED4;

void func_00213AA8(u8 *arg0) {
    if (D_002397FE == 1) {
        f32 step = 0.3f / D_0023AEFC;
        f32 low = 0.8f;
        f32 high = 1.0f;
        f32 v = *(f32 *)(arg0 + 0x5C);
        if (D_0023AED4 == 1) {
            v -= step;
            if (v < low) {
                v = low;
            }
        } else {
            v += step;
            if (high < v) {
                v = high;
            }
        }
        *(f32 *)(arg0 + 0x5C) = v;
    }
}
