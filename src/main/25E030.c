#include "common.h"

extern f32 SpecThreshold[3];
extern s32 njCnkGaMultiLightSwitch[];

void SpecSetThreshold(f32 x, f32 y, f32 z) {
    SpecThreshold[0] = z;
    SpecThreshold[1] = y;
    SpecThreshold[2] = x;
}

void njCnkSetGaMultiLightSwitch(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            njCnkGaMultiLightSwitch[j] = value;
        }
    } else {
        njCnkGaMultiLightSwitch[i - 1] = value;
    }
}
