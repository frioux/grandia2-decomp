#include "common.h"

extern s32 D_0023AFE4;

void func_0021A548(s32 value) {
    D_0023AFE4 = value;
}

s32 func_0021A558(void) {
    return D_0023AFE4;
}

extern u8 *D_0023A3D4;
extern s32 D_00239E68[8];
extern u8 *D_00249490;
extern u8 *D_00249494;

void func_0021A568(void) {
    D_00239E68[0] = *(s32 *)0x10046C;
    D_00249490 = D_0023A3D4;
    D_00249494 = D_0023A3D4 + 0x8000;
    D_00239E68[1] = *(s32 *)0x100484;
    D_00239E68[2] = *(s32 *)0x100540;
    D_00239E68[3] = *(s32 *)0x100558;
    D_00239E68[5] = D_00239E68[4] = *(s32 *)0x103300;
    D_00239E68[7] = D_00239E68[6] = *(s32 *)0x100454;
}
