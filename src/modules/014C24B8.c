#include "common.h"

f32 func_014C24B8(s32 a0) {
    if (a0 < 0) {
        return 0.0f;
    } else if (a0 < 20) {
        return (3.0f - ((((f32)a0) / 2e+01f) * 0.9f));
    } else if (a0 < 40) {
        return (2.1f - ((((f32)(a0 - 20)) / 2e+01f) * 0.6f));
    } else if (a0 < 58) {
        return (1.5f - ((((f32)(a0 - 40)) / 18.0f) * 0.3f));
    } else if (a0 < 76) {
        return (1.2f - ((((f32)(a0 - 58)) / 18.0f) * 0.2f));
    } else {
        return (1.0f - ((((f32)(a0 - 76)) / 36.0f) * 0.25f));
    }
}
