#include "common.h"

extern u8 *gFldRainSplashes;

void FldRainSplashKill(s32 arg0) {
    s32 temp_new;
    temp_new = arg0 * 0x10;
    *(gFldRainSplashes + temp_new) = 0;
}

extern s32 gFldRainDropCount;
extern f32 gFldRainSpawnHeight;
extern f32 gFldRainFloorHeight;
extern f32 gFldRainSpread;
extern f32 gFldRainDropRate;
extern s32 gFldRainSplashCount;
extern s32 gFldRainTriCull;
extern s32 gFldRainShowRoofs;
extern s32 gFldRainSplashMode;
extern s32 gFldRainQuadsOn;
extern s32 gFldRainVertexCount;
extern f32 gFldRainStreakLength;
extern f32 gFldRainVelocity[3];
extern f32 gFldRainSplashRate;
extern s32 gFldRainTriCount;

void FldRainGetSetup(f32 *out, f32 *out2) {
    out[0] = gFldRainDropCount;
    out[1] = gFldRainSpawnHeight;
    out[2] = gFldRainFloorHeight;
    out[3] = gFldRainSpread;
    out[4] = gFldRainDropRate;
    out[5] = gFldRainVelocity[0];
    out[6] = gFldRainVelocity[1];
    out[7] = gFldRainVelocity[2];
    out[8] = gFldRainStreakLength;
    out[9] = gFldRainSplashCount;
    out[10] = gFldRainSplashRate;
    out[11] = gFldRainTriCull;
    out[12] = gFldRainShowRoofs;
    out[13] = gFldRainSplashMode;
    out[14] = gFldRainQuadsOn;
    out2[0] = gFldRainVertexCount;
    out2[1] = gFldRainTriCount;
}
