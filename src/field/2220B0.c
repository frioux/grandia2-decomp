#include "common.h"
#include "slots.h"

extern s32 gFogOn;
extern s32 gFogDirty;

void FogOn(void) {
    gFogOn = 1;
    gFogDirty = 1;
}

void FogOff(void) {
    gFogOn = 0;
}

s32 FogIsOn(void) {
    return gFogOn;
}

extern f32 gFogFar;
extern s32 gFogColor;

void FogApply(void) {
    s32 v = thFogDensityFromDepth(-gFogFar);

    njSetFogDensity(v);
    njSetFogColor(gFogColor);
    gFogDirty = 1;
}
