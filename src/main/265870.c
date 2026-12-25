#include "common.h"

extern s32 D_00BB5758;
extern u8 D_00BB47B8[];
extern void func_00265748(u8 *, s32, s32);

void func_00265870(void) {
    s32 n = D_00BB5758;

    if (n >= 2) {
        func_00265748(D_00BB47B8, 0, n - 1);
    }
}
