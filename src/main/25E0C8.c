#include "common.h"

extern s32 njCnkGaMultiSpotLightSwitchTable[];

void njCnkSetGaMultiSpotLightSwitch(s32 index, s32 value) {
    njCnkGaMultiSpotLightSwitchTable[index] = value;
}
