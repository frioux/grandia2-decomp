#include "common.h"
#include "slots.h"

extern s32 D_0023AFE4;

void func_0021A548(s32 value) {
    D_0023AFE4 = value;
}

s32 func_0021A558(void) {
    return D_0023AFE4;
}

extern u8 *gFieldWorkBuffer;
extern s32 D_00239E68[8];
extern u8 *D_00249490;
extern u8 *D_00249494;

void func_0021A568(void) {
    D_00239E68[0] = *(s32 *)njCnkEasyDrawModelSlot;
    D_00249490 = gFieldWorkBuffer;
    D_00249494 = gFieldWorkBuffer + 0x8000;
    D_00239E68[1] = *(s32 *)njCnkEasyMultiDrawModelSlot;
    D_00239E68[2] = *(s32 *)njCnkSimpleDrawModelSlot;
    D_00239E68[3] = *(s32 *)njCnkSimpleMultiDrawModelSlot;
    D_00239E68[5] = D_00239E68[4] = *(s32 *)njCnkGaMultiDrawModelSlot;
    D_00239E68[7] = D_00239E68[6] = *(s32 *)njCnkDrawModelSlot;
}
