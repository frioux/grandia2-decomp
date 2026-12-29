#include "common.h"

extern f32 gFldRainSpawnHeight;
extern f32 D_0023B1A8;
extern f32 gFldRainSpread;
extern f32 D_0023B1B0;
extern f32 D_0023B1B8;
extern f32 D_0023B1BC;
extern f32 D_0023B1C0;
extern f32 D_0023B1C4;
extern f32 D_0023B1CC;
extern s32 gFldRainTriCull;
extern s32 D_0023B1EC;
extern s32 D_0023B1F0;
extern s32 D_0023B1F4;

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
        D_0023B1A8 = (arg0->unk8);
    }
    if (arg1 & 8) {
        gFldRainSpread = (arg0->unkC);
    }
    if (arg1 & 0x10) {
        D_0023B1B0 = (arg0->unk10);
    }
    if (arg1 & 0x20) {
        D_0023B1B8 = (arg0->unk14);
    }
    if (arg1 & 0x40) {
        D_0023B1BC = (arg0->unk18);
    }
    if (arg1 & 0x80) {
        D_0023B1C0 = (arg0->unk1C);
    }
    if (arg1 & 0x100) {
        D_0023B1C4 = (arg0->unk20);
    }
    if (arg1 & 0x400) {
        D_0023B1CC = (arg0->unk28);
    }
    if (arg1 & 0x800) {
        gFldRainTriCull = (s32) (arg0->unk2C) & 1;
    }
    if (arg1 & 0x1000) {
        D_0023B1EC = (s32) (arg0->unk30) & 1;
    }
    if (arg1 & 0x2000) {
        D_0023B1F0 = (s32) (arg0->unk34) & 3;
    }
    if (arg1 & 0x4000) {
        D_0023B1F4 = (s32) (arg0->unk38) & 1;
    }
}

extern s32 D_0023B1D0;
extern s32 D_0023B1D4;
extern s32 D_0023B1D8;
extern s32 D_0023B1DC;
extern s32 D_0023B1E0;
extern s32 D_0023B1E4;

void FldRainGetFlags(s32 *out) {
    out[0] = D_0023B1D0;
    out[1] = D_0023B1D4;
    out[2] = D_0023B1D8;
    out[3] = D_0023B1DC;
    out[4] = D_0023B1E0;
    out[5] = D_0023B1E4;
}
