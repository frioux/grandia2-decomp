#include "common.h"

extern s32 func_001B74C0();
extern s32 func_001FCDE8();
extern u16 D_00236CC0;
extern s16 D_00236EA4;
extern s32 D_002373F8;
extern u8 D_002397E9;
extern u8 D_002397EA;
extern s32 D_002397F0;

void func_001B71D8(void) {
    s32 temp_v0;

    if (D_002397F0 != 0) {
        temp_v0 = func_001B74C0();
        if (temp_v0 == 1) {
            if (D_002397E9 == 0) {
                if (D_002397EA == 0) {
                    if ((func_001FCDE8() != temp_v0) && (D_002373F8 != 0) && (D_00236CC0 != 0xFFFF) && ((D_00236CC0 & 0xF000) != 0xE000)) {
                        goto block_8;
                    }
                }
            } else {
block_8:
                D_00236EA4 = 0;
            }
        }
    }
}
