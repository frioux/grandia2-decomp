#include "common.h"

extern f32 envShadowLightBlend;

void EnvShadowSetLightBlend(f32 value) {
    if (value < 0.0f) {
        envShadowLightBlend = 0.0f;
    } else if (1.0f <= value) {
        envShadowLightBlend = 1.0f;
    } else {
        envShadowLightBlend = value;
    }
}
