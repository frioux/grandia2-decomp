#include "common.h"
#include "slots.h"

extern s32 gFogOn;
extern s32 D_00249514;

void FogOn(void) {
    gFogOn = 1;
    D_00249514 = 1;
}

void FogOff(void) {
    gFogOn = 0;
}

s32 FogIsOn(void) {
    return gFogOn;
}

extern f32 D_0023B168;
extern s32 gFogColor;

void func_002220E8(void) {
    s32 v = func_002590B0(-D_0023B168);

    func_0025CCC0(v);
    njSetFogColor(gFogColor);
    D_00249514 = 1;
}
