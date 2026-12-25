#include "common.h"

extern void func_00208BF0();
extern s32 D_00239500;
extern s32 D_00239508;
extern s32 D_00247278;
extern s32 D_00247274;

void func_001FCF30(void) {
    s32 temp_a1;
    temp_a1 = D_00247278;
    D_00247274 = temp_a1;
    if (D_00239508 != 0) {
        func_00208BF0(D_00239508, temp_a1);
    }
    if (D_00239500 != 0) {
        func_00208BF0(D_00239500);
    }
}
