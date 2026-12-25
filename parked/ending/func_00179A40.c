#include "common.h"

#pragma nosched
extern s32 D_00182884;

void func_00179A40(u16 *arg0, s32 *arg1, s32 *arg2) {
    s32 temp_a0;
    s32 var_v0;
    int new_var;
    if ((*arg0) >= 0x100U) {
        new_var = 0xD0;
        var_v0 = ((*arg0) & 0xFF) + (new_var = (((((u32) ((*arg0) & 0xF00)) >> 8) + 1) * new_var) - 0x20);
    } else {
        var_v0 = (*arg0) - 0x20;
    }
    temp_a0 = var_v0 * 2;
    *arg1 = (s32) (*((u8 *) (temp_a0 + D_00182884)));
    *arg2 = (s32) (*((u8 *) (((u8 *) (temp_a0 + D_00182884)) + 1)));
}
