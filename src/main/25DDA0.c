#include "common.h"

extern f32 njCnkGaMultiLightAlphaTable[];
extern f32 njCnkGaMultiLightColorR[];
extern f32 njCnkGaMultiLightColorG[];
extern f32 njCnkGaMultiLightColorB[];

void njCnkSetGaMultiLightAlpha(s32 index, f32 value) {
    njCnkGaMultiLightAlphaTable[index - 1] = value;
}

void njCnkSetGaMultiLightColor(s32 index, f32 x, f32 y, f32 z) {
    njCnkGaMultiLightColorR[index - 1] = x;
    njCnkGaMultiLightColorG[index - 1] = y;
    njCnkGaMultiLightColorB[index - 1] = z;
}
