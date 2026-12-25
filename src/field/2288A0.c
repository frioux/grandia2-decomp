#include "common.h"

extern void func_00228A68(s32);
extern void func_00229428(s32, s32);
extern void *D_0023B2C0;
extern s32 *D_0023B2C4;

void func_002288A0(void) {
}

void func_002288A8(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    temp_s1_2 = *((s32 *) (((u8 *) D_0023B2C0) + 0));
    var_s0 = 0;
    if (temp_s1_2 > 0) {
        do {
            (*((s32 (**)()) 0x10087C))();
            temp_a0 = var_s0 * 0xC0;
            var_s0 += 1;
            func_00228A68((*((s32 *) (((u8 *) D_0023B2C0) + 4))) + temp_a0);
            (*((s32 (**)()) 0x10080C))();
        }
        while (var_s0 < temp_s1_2);
    }
    temp_s1_2 = *((s32 *) (((u8 *) D_0023B2C4) + 0));
    var_s0_2 = 0;
    if (temp_s1_2 > 0) {
        var_s2 = 0;
        do {
            temp_a0_2 = var_s0_2;
            var_s0_2 += 1;
            func_00229428(temp_a0_2, (*((s32 *) (((u8 *) D_0023B2C4) + 4))) + var_s2);
            var_s2 += 0x30;
        }
        while (var_s0_2 < temp_s1_2);
    }
}
