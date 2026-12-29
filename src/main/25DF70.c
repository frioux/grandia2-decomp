#include "common.h"

extern f32 njCnkGaMultiLightRangeNear[];
extern f32 njCnkGaMultiLightRangeFar[];
extern s32 njCnkGaMultiLightSpecular[];

void njCnkSetGaMultiLightRange(s32 index, f32 a, f32 b) {
    njCnkGaMultiLightRangeNear[index - 2] = a;
    njCnkGaMultiLightRangeFar[index - 2] = b;
}

void njCnkSetGaMultiLightSpecular(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            njCnkGaMultiLightSpecular[j] = value;
        }
    } else {
        njCnkGaMultiLightSpecular[i - 1] = value;
    }
}
