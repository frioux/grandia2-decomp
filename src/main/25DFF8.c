#include "common.h"

extern f32 njCnkGaMultiLightSpecularIntensity[];

void njCnkSetGaMultiLightSpecularIntensity(s32 index, f32 value) {
    njCnkGaMultiLightSpecularIntensity[index - 1] = value;
}
