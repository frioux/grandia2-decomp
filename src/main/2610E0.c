#include "common.h"

extern void sceDmaReset(s32);
extern void func_00260408();
extern void func_002604D8();
extern void func_00260530(s32, s32);
extern void func_00260808();

void func_002610E0(void) {
    sceDmaReset(1);
}

void func_002610E8(s32 arg0, s32 arg1) {
    func_00260408();
    func_002604D8();
    func_00260530(arg0, arg1);
    func_00260808();
}

extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;

void func_00261130(u16 format) {
    switch (format & 0x3800) {
    case 0x0:
        njBlendSrcMode = 11;
        break;
    case 0x800:
        njBlendSrcMode = 10;
        break;
    case 0x1000:
        njBlendSrcMode = 3;
        break;
    case 0x1800:
        njBlendSrcMode = 5;
        break;
    case 0x2000:
        njBlendSrcMode = 8;
        break;
    case 0x2800:
        njBlendSrcMode = 6;
        break;
    case 0x3000:
        njBlendSrcMode = 2;
        break;
    case 0x3800:
        njBlendSrcMode = 4;
        break;
    }
    switch (format & 0x700) {
    case 0x0:
        njBlendDstMode = 11;
        break;
    case 0x100:
        njBlendDstMode = 10;
        break;
    case 0x200:
        njBlendDstMode = 9;
        break;
    case 0x300:
        njBlendDstMode = 7;
        break;
    case 0x400:
        njBlendDstMode = 8;
        break;
    case 0x500:
        njBlendDstMode = 6;
        break;
    case 0x600:
        njBlendDstMode = 2;
        break;
    case 0x700:
        njBlendDstMode = 4;
        break;
    }
}
