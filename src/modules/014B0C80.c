#include "common.h"
#include "btl_slots.h"


f32 func_014B0C80(s32 a0) {
    if (a0 < 60) {
        return ((njSin((((s32)((((f32)a0) / 6e+01f) * 32767.0f)) - 0x4000)) * 0.5f) + 0.5f);
    } else if (a0 < 120) {
        return 1.0f;
    } else if (a0 < 160) {
        return ((njSin((((s32)((((f32)(a0 - 120)) / 4e+01f) * 32767.0f)) + 0x4000)) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
