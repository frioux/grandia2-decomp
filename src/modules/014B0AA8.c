#include "common.h"
#include "btl_slots.h"


f32 func_014B0AA8(s32 a0) {
    if (a0 < 24) {
        return njSin((s32)(acosf((f32)a0 / 24.0f - 1.0f) * 65536.0 / 6.283184));
    } else if (a0 < 80) {
        return 1.0f;
    } else if (a0 < 128) {
        return njSin((s32)(acosf((f32)(a0 - 32) / 48.0f - 1.0f) * 65536.0 / 6.283184));
    } else {
        return 0.0f;
    }
}
