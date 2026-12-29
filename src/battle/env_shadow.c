/* The ground shadows' set up. */
#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[11];
} Rec2Cb;

extern f32 envShadowLightBlend;
extern Rec2Cb *envShadowLightPosition;
extern Rec2Cb btlPointLightPositions[];

void EnvShadowInit(void) {
    envShadowLightBlend = 0;
    envShadowLightPosition = 0;
}

void func_00125080(void) {
}

void EnvShadowSetLightSource(s32 value) {
    envShadowLightPosition = value;
}

void EnvShadowSetLightSlot(s32 i) {
    if (i < 0) {
        i = 0;
    }
    envShadowLightPosition = &btlPointLightPositions[i];
}

void EnvShadowSetLightBlend(f32 value) {
    if (value < 0.0f) {
        envShadowLightBlend = 0.0f;
    } else if (1.0f <= value) {
        envShadowLightBlend = 1.0f;
    } else {
        envShadowLightBlend = value;
    }
}
