#include "common.h"

extern void func_00255878(s32);
extern s32 D_40B760;
extern s32 D_40B7A0;

void func_00256498(void) {
}

void func_002564A0(void) {
}

void func_002564A8(void) {
}

void func_002564B0(void) {
}

void func_002564B8(void) {
}

void func_002564C0(void) {
}

void func_002564C8(void) {
}

void func_002564D0(void) {
}

void func_002564D8(void) {
}

void func_002564E0(void) {
}

void func_002564E8(void) {
}

s32 func_002564F0(void) {
    return 0;
}

void func_002564F8(void) {
}

void func_00256500(void) {
    s32 *var_v0;
    s32 *var_v1;
    s32 var_a0;

    var_v0 = &D_40B760;
    var_v1 = &D_40B7A0;
    var_a0 = 3;
    do {
        *(f32 *)((u8 *)(var_v1) + 0) = 1.0f;
        var_a0 -= 1;
        *(f32 *)((u8 *)(var_v0) + 0) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 4) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 4) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 8) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 8) = 1.0f;
        *(f32 *)((u8 *)(var_v1) + 0xC) = 1.0f;
        *(f32 *)((u8 *)(var_v0) + 0xC) = 1.0f;
        var_v1 += 4;
        var_v0 += 4;
    } while (var_a0 >= 0);
    func_00255878(var_a0);
}
