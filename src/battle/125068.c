#include "common.h"
#include "battle.h"

extern f32 envShadowLightBlend;
extern s32 envShadowLightPosition;

void EnvShadowInit(void) {
    envShadowLightBlend = 0;
    envShadowLightPosition = 0;
}
