#include "common.h"

extern f32 D_002E7138[3];
extern s32 njCnkGaMultiLightSwitch[];

void SpecSetThreshold(f32 x, f32 y, f32 z) {
    D_002E7138[0] = z;
    D_002E7138[1] = y;
    D_002E7138[2] = x;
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
