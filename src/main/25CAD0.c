#include "common.h"

extern s32 njCheapShadowSet;
extern s32 njCheapShadowMode;

void njSetCheapShadowMode(s32 arg0) {
    njCheapShadowSet = 1;
    njCheapShadowMode = arg0;
}
