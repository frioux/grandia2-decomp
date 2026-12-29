#include "common.h"

extern u8 gSndManager[];
extern f32 gSndDistanceScale;
extern f32 gSndDepthScale;
extern s32 gSndEmittersEnabled;

u8 *SndGetManager(void) {
    return gSndManager;
}

void SndSetDistanceScale(f32 value) {
    gSndDistanceScale = value;
}

f32 SndGetDistanceScale(void) {
    return gSndDistanceScale;
}

void SndSetDepthScale(f32 value) {
    gSndDepthScale = value;
}

f32 SndGetDepthScale(void) {
    return gSndDepthScale;
}

void SndSetEmittersEnabled(s32 unused, s32 enabled) {
    gSndEmittersEnabled = enabled;
}
