#include "common.h"

extern f32 D_0023B1A4;
extern f32 D_0023B1A8;
extern f32 D_0023B1AC;
extern f32 D_0023B1B0;
extern f32 D_0023B1B8;
extern f32 D_0023B1BC;
extern f32 D_0023B1C0;
extern f32 D_0023B1C4;
extern f32 D_0023B1CC;
extern s32 D_0023B1E8;
extern s32 D_0023B1EC;
extern s32 D_0023B1F0;
extern s32 D_0023B1F4;

void func_00223B30(void *arg0, s32 arg1) {
    if (arg1 & 2) {
        D_0023B1A4 = (*(f32 *)((u8 *)(arg0) + 4));
    }
    if (arg1 & 4) {
        D_0023B1A8 = (*(f32 *)((u8 *)(arg0) + 8));
    }
    if (arg1 & 8) {
        D_0023B1AC = (*(f32 *)((u8 *)(arg0) + 0xC));
    }
    if (arg1 & 0x10) {
        D_0023B1B0 = (*(f32 *)((u8 *)(arg0) + 0x10));
    }
    if (arg1 & 0x20) {
        D_0023B1B8 = (*(f32 *)((u8 *)(arg0) + 0x14));
    }
    if (arg1 & 0x40) {
        D_0023B1BC = (*(f32 *)((u8 *)(arg0) + 0x18));
    }
    if (arg1 & 0x80) {
        D_0023B1C0 = (*(f32 *)((u8 *)(arg0) + 0x1C));
    }
    if (arg1 & 0x100) {
        D_0023B1C4 = (*(f32 *)((u8 *)(arg0) + 0x20));
    }
    if (arg1 & 0x400) {
        D_0023B1CC = (*(f32 *)((u8 *)(arg0) + 0x28));
    }
    if (arg1 & 0x800) {
        D_0023B1E8 = (s32) (*(f32 *)((u8 *)(arg0) + 0x2C)) & 1;
    }
    if (arg1 & 0x1000) {
        D_0023B1EC = (s32) (*(f32 *)((u8 *)(arg0) + 0x30)) & 1;
    }
    if (arg1 & 0x2000) {
        D_0023B1F0 = (s32) (*(f32 *)((u8 *)(arg0) + 0x34)) & 3;
    }
    if (arg1 & 0x4000) {
        D_0023B1F4 = (s32) (*(f32 *)((u8 *)(arg0) + 0x38)) & 1;
    }
}

extern s32 D_0023B1D0;
extern s32 D_0023B1D4;
extern s32 D_0023B1D8;
extern s32 D_0023B1DC;
extern s32 D_0023B1E0;
extern s32 D_0023B1E4;

void func_00223C70(s32 *out) {
    out[0] = D_0023B1D0;
    out[1] = D_0023B1D4;
    out[2] = D_0023B1D8;
    out[3] = D_0023B1DC;
    out[4] = D_0023B1E0;
    out[5] = D_0023B1E4;
}
