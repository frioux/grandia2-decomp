#include "common.h"

extern void FieldHeapFree(s32);
extern s32 D_0023950C;
extern s32 D_00239510;
extern s32 D_00239514;
extern s32 D_00239500;
extern s32 D_00239508;

void func_001FF118(void) {
    if (D_00239510 != 0) {
        FieldHeapFree(D_00239514);
        D_0023950C = 0xFFFF;
        D_00239510 = 0;
        D_00239514 = 0;
    }
}

void func_001FF168(void) {
    if (D_00239508 != 0) {
        FieldHeapFree(D_00239508);
        D_00239508 = 0;
    }
    if (D_00239500 != 0) {
        FieldHeapFree(D_00239500);
        D_00239500 = 0;
    }
}
