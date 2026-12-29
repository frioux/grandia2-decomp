#include "common.h"

extern f32 gFldRainSpawnHeight;
extern f32 gFldRainFloorHeight;
extern f32 gFldRainSpread;
extern f32 gFldRainDropRate;
extern f32 gFldRainVelocity;
extern f32 gFldRainVelocityY;
extern f32 gFldRainVelocityZ;
extern f32 gFldRainStreakLength;
extern f32 gFldRainSplashRate;
extern s32 gFldRainTriCull;
extern s32 gFldRainShowRoofs;
extern s32 gFldRainSplashMode;
extern s32 gFldRainQuadsOn;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x4];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
} S223B30_arg0;

void FldRainSetSetup(S223B30_arg0 *arg0, s32 arg1) {
    if (arg1 & 2) {
        gFldRainSpawnHeight = (arg0->unk4);
    }
    if (arg1 & 4) {
        gFldRainFloorHeight = (arg0->unk8);
    }
    if (arg1 & 8) {
        gFldRainSpread = (arg0->unkC);
    }
    if (arg1 & 0x10) {
        gFldRainDropRate = (arg0->unk10);
    }
    if (arg1 & 0x20) {
        gFldRainVelocity = (arg0->unk14);
    }
    if (arg1 & 0x40) {
        gFldRainVelocityY = (arg0->unk18);
    }
    if (arg1 & 0x80) {
        gFldRainVelocityZ = (arg0->unk1C);
    }
    if (arg1 & 0x100) {
        gFldRainStreakLength = (arg0->unk20);
    }
    if (arg1 & 0x400) {
        gFldRainSplashRate = (arg0->unk28);
    }
    if (arg1 & 0x800) {
        gFldRainTriCull = (s32) (arg0->unk2C) & 1;
    }
    if (arg1 & 0x1000) {
        gFldRainShowRoofs = (s32) (arg0->unk30) & 1;
    }
    if (arg1 & 0x2000) {
        gFldRainSplashMode = (s32) (arg0->unk34) & 3;
    }
    if (arg1 & 0x4000) {
        gFldRainQuadsOn = (s32) (arg0->unk38) & 1;
    }
}

extern s32 gFldRainCameraMode;
extern s32 gFldRainAdditive;
extern s32 gFldRainHeadAlpha;
extern s32 gFldRainTailAlpha;
extern s32 gFldRainHeadShade;
extern s32 gFldRainTailShade;

void FldRainGetFlags(s32 *out) {
    out[0] = gFldRainCameraMode;
    out[1] = gFldRainAdditive;
    out[2] = gFldRainHeadAlpha;
    out[3] = gFldRainTailAlpha;
    out[4] = gFldRainHeadShade;
    out[5] = gFldRainTailShade;
}
