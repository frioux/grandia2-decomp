#include "common.h"

extern s32 D_002E7658[];

void njCnkSetGaMultiSpotLightSwitch(s32 index, s32 value) {
    D_002E7658[index] = value;
}
