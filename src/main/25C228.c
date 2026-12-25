#include "common.h"

extern f32 func_00257DD0(s32);
extern f32 func_0025D528(s32);
extern void *D_002E6BA0;

void func_0025C228(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f16;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    void *var_s1;

    var_s1 = arg0;
    temp_f20 = func_0025D528(arg1);
    temp_f16 = func_00257DD0(arg1);
    if (var_s1 == 0) {
        var_s1 = D_002E6BA0;
    }
    temp_f4 = *(f32 *)((u8 *)(var_s1) + 0);
    temp_f5 = *(f32 *)((u8 *)(var_s1) + 4);
    temp_f6 = *(f32 *)((u8 *)(var_s1) + 8);
    temp_f7 = *(f32 *)((u8 *)(var_s1) + 0xC);
    temp_f3 = *(f32 *)((u8 *)(var_s1) + 0x20);
    temp_f2 = *(f32 *)((u8 *)(var_s1) + 0x24);
    temp_f1 = *(f32 *)((u8 *)(var_s1) + 0x28);
    temp_f0 = *(f32 *)((u8 *)(var_s1) + 0x2C);
    *(f32 *)((u8 *)(var_s1) + 0) = (f32) ((temp_f4 * temp_f16) - (temp_f3 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 4) = (f32) ((temp_f5 * temp_f16) - (temp_f2 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 8) = (f32) ((temp_f6 * temp_f16) - (temp_f1 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0xC) = (f32) ((temp_f7 * temp_f16) - (temp_f0 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x20) = (f32) ((temp_f3 * temp_f16) + (temp_f4 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x24) = (f32) ((temp_f2 * temp_f16) + (temp_f5 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x28) = (f32) ((temp_f1 * temp_f16) + (temp_f6 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x2C) = (f32) ((temp_f0 * temp_f16) + (temp_f7 * temp_f20));
}

void func_0025C320(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f16;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    void *var_s1;

    var_s1 = arg0;
    temp_f20 = func_0025D528(arg1);
    temp_f16 = func_00257DD0(arg1);
    if (var_s1 == 0) {
        var_s1 = D_002E6BA0;
    }
    temp_f4 = *(f32 *)((u8 *)(var_s1) + 0);
    temp_f5 = *(f32 *)((u8 *)(var_s1) + 4);
    temp_f6 = *(f32 *)((u8 *)(var_s1) + 8);
    temp_f7 = *(f32 *)((u8 *)(var_s1) + 0xC);
    temp_f3 = *(f32 *)((u8 *)(var_s1) + 0x10);
    temp_f2 = *(f32 *)((u8 *)(var_s1) + 0x14);
    temp_f1 = *(f32 *)((u8 *)(var_s1) + 0x18);
    temp_f0 = *(f32 *)((u8 *)(var_s1) + 0x1C);
    *(f32 *)((u8 *)(var_s1) + 0) = (f32) ((temp_f4 * temp_f16) + (temp_f3 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 4) = (f32) ((temp_f5 * temp_f16) + (temp_f2 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 8) = (f32) ((temp_f6 * temp_f16) + (temp_f1 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0xC) = (f32) ((temp_f7 * temp_f16) + (temp_f0 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x10) = (f32) ((temp_f3 * temp_f16) - (temp_f4 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x14) = (f32) ((temp_f2 * temp_f16) - (temp_f5 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x18) = (f32) ((temp_f1 * temp_f16) - (temp_f6 * temp_f20));
    *(f32 *)((u8 *)(var_s1) + 0x1C) = (f32) ((temp_f0 * temp_f16) - (temp_f7 * temp_f20));
}
