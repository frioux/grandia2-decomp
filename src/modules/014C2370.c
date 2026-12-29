#include "common.h"
#include "btl_slots.h"


f32 func_014C2370(s32 a0) {
    f32 v4;
    if (a0 < 61) {
        return (1.0f - ((njCos(((a0 * 0x8000) / 60)) * 0.5f) + 0.5f));
    } else if (a0 < 77) {
        return 1.0f;
    } else if (a0 < 93) {
        v4 = (((f32)(a0 - 76)) / 16.0f);
        return (1.0f - (v4 * v4));
    } else {
        return 0.0f;
    }
}
