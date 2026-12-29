#include "common.h"

extern s32 gFldRainCameraMode;
extern s32 gFldRainAdditive;
extern s32 gFldRainHeadAlpha;
extern s32 gFldRainTailAlpha;
extern s32 gFldRainHeadShade;
extern s32 gFldRainTailShade;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9[0x3];
    u8 unkC;
    u8 padD[0x3];
    u8 unk10;
    u8 pad11[0x3];
    u8 unk14;
} S223CC0_arg0;

void FldRainSetFlags(S223CC0_arg0 *arg0, s32 arg1) {
    if (arg1 & 1) {
        gFldRainCameraMode = arg0->unk0 & 1;
    }
    if (arg1 & 2) {
        gFldRainAdditive = arg0->unk4 & 1;
    }
    if (arg1 & 4) {
        gFldRainHeadAlpha = (s32) arg0->unk8;
    }
    if (arg1 & 8) {
        gFldRainTailAlpha = (s32) arg0->unkC;
    }
    if (arg1 & 0x10) {
        gFldRainHeadShade = (s32) arg0->unk10;
    }
    if (arg1 & 0x20) {
        gFldRainTailShade = (s32) arg0->unk14;
    }
}
