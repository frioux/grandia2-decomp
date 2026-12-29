#include "common.h"

extern u8 *gFldRainSplashes;

void FldRainSplashKill(s32 arg0) {
    s32 temp_new;
    temp_new = arg0 * 0x10;
    *(gFldRainSplashes + temp_new) = 0;
}

extern s32 gFldRainDropCount;
extern f32 gFldRainSpawnHeight;
extern f32 D_0023B1A8;
extern f32 gFldRainSpread;
extern f32 D_0023B1B0;
extern s32 gFldRainSplashCount;
extern s32 gFldRainTriCull;
extern s32 D_0023B1EC;
extern s32 D_0023B1F0;
extern s32 D_0023B1F4;
extern s32 gFldRainVertexCount;
extern f32 D_0023B1C4;
extern f32 D_0023B1B8[3];
extern f32 D_0023B1CC;
extern s32 gFldRainTriCount;

void FldRainGetSetup(f32 *out, f32 *out2) {
    out[0] = gFldRainDropCount;
    out[1] = gFldRainSpawnHeight;
    out[2] = D_0023B1A8;
    out[3] = gFldRainSpread;
    out[4] = D_0023B1B0;
    out[5] = D_0023B1B8[0];
    out[6] = D_0023B1B8[1];
    out[7] = D_0023B1B8[2];
    out[8] = D_0023B1C4;
    out[9] = gFldRainSplashCount;
    out[10] = D_0023B1CC;
    out[11] = gFldRainTriCull;
    out[12] = D_0023B1EC;
    out[13] = D_0023B1F0;
    out[14] = D_0023B1F4;
    out2[0] = gFldRainVertexCount;
    out2[1] = gFldRainTriCount;
}
