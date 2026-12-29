#include "common.h"

extern s32 D_0023B1D0;
extern s32 D_0023B1D4;
extern s32 D_0023B1D8;
extern s32 D_0023B1DC;
extern s32 D_0023B1E0;
extern s32 D_0023B1E4;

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
        D_0023B1D0 = arg0->unk0 & 1;
    }
    if (arg1 & 2) {
        D_0023B1D4 = arg0->unk4 & 1;
    }
    if (arg1 & 4) {
        D_0023B1D8 = (s32) arg0->unk8;
    }
    if (arg1 & 8) {
        D_0023B1DC = (s32) arg0->unkC;
    }
    if (arg1 & 0x10) {
        D_0023B1E0 = (s32) arg0->unk10;
    }
    if (arg1 & 0x20) {
        D_0023B1E4 = (s32) arg0->unk14;
    }
}
