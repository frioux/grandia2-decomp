#include "common.h"

extern f32 D_002E7148;
extern s32 njCnkGaMultiLightNum;

void LightSetCalcThreshold(f32 value) {
    D_002E7148 = value;
}

void njCnkSetGaMultiLightNum(s32 value) {
    njCnkGaMultiLightNum = value;
}
