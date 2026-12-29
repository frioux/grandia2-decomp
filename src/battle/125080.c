#include "common.h"
#include "battle.h"

extern s32 envShadowLightPosition;

void func_00125080(void) {
}

void EnvShadowSetLightSource(s32 value) {
    envShadowLightPosition = value;
}
