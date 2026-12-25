#include "common.h"

extern s32 D_0023B1D0;
extern s32 D_0023B1D4;
extern s32 D_0023B1D8;
extern s32 D_0023B1DC;
extern s32 D_0023B1E0;
extern s32 D_0023B1E4;

void func_00223CC0(void *arg0, s32 arg1) {
    if (arg1 & 1) {
        D_0023B1D0 = *(s32 *)((u8 *)(arg0) + 0) & 1;
    }
    if (arg1 & 2) {
        D_0023B1D4 = *(s32 *)((u8 *)(arg0) + 4) & 1;
    }
    if (arg1 & 4) {
        D_0023B1D8 = (s32) *(u8 *)((u8 *)(arg0) + 8);
    }
    if (arg1 & 8) {
        D_0023B1DC = (s32) *(u8 *)((u8 *)(arg0) + 0xC);
    }
    if (arg1 & 0x10) {
        D_0023B1E0 = (s32) *(u8 *)((u8 *)(arg0) + 0x10);
    }
    if (arg1 & 0x20) {
        D_0023B1E4 = (s32) *(u8 *)((u8 *)(arg0) + 0x14);
    }
}
