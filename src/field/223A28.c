#include "common.h"

extern u8 *gFldRainSplashes;

void FldRainSplashKill(s32 arg0) {
    s32 temp_new;
    temp_new = arg0 * 0x10;
    *(gFldRainSplashes + temp_new) = 0;
}

extern s32 gFldRainDropCount;
extern f32 D_0023B1A4;
extern f32 D_0023B1A8;
extern f32 D_0023B1AC;
extern f32 D_0023B1B0;
extern s32 D_0023B1C8;
extern s32 D_0023B1E8;
extern s32 D_0023B1EC;
extern s32 D_0023B1F0;
extern s32 D_0023B1F4;
extern s32 D_0023B198;
extern f32 D_0023B1C4;
extern f32 D_0023B1B8[3];
extern f32 D_0023B1CC;
extern s32 D_0023B19C;

void FldRainGetSetup(f32 *out, f32 *out2) {
    out[0] = gFldRainDropCount;
    out[1] = D_0023B1A4;
    out[2] = D_0023B1A8;
    out[3] = D_0023B1AC;
    out[4] = D_0023B1B0;
    out[5] = D_0023B1B8[0];
    out[6] = D_0023B1B8[1];
    out[7] = D_0023B1B8[2];
    out[8] = D_0023B1C4;
    out[9] = D_0023B1C8;
    out[10] = D_0023B1CC;
    out[11] = D_0023B1E8;
    out[12] = D_0023B1EC;
    out[13] = D_0023B1F0;
    out[14] = D_0023B1F4;
    out2[0] = D_0023B198;
    out2[1] = D_0023B19C;
}
