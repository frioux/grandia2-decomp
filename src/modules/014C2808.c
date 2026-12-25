#include "common.h"

f32 func_014C2808(s32 a0) {
    f32 v4;
    if (a0 < 49) {
        return 0.0f;
        return;
    }
    if (a0 < 77) {
        v4 = (((f32)(a0 - 48)) / 28.0f);
        return (v4 * v4);
        return;
    }
    if (a0 < 113) {
        v4 = (((f32)(a0 - 76)) / 36.0f);
        return (((1.0f - (v4 * v4)) + (1.0f - v4)) * 0.5f);
        return;
    }
    return 0.0f;
}
