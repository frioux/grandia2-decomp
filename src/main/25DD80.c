#include "common.h"

extern f32 LightCalcThreshold;
extern s32 njCnkGaMultiLightNum;

void LightSetCalcThreshold(f32 value) {
    LightCalcThreshold = value;
}

void njCnkSetGaMultiLightNum(s32 value) {
    njCnkGaMultiLightNum = value;
}
