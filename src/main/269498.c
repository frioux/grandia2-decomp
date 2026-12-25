#include "common.h"

void func_00269498(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 4) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void func_002694B8(f32 *arg0, f32 *arg1) {
    f32 *var_a0;
    f32 *var_a1;
    f32 temp_f0;
    s32 var_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v0 = 0xF;
    do {
        temp_f0 = *var_a1;
        var_v0 -= 1;
        var_a1 += 1;
        *var_a0 = temp_f0;
        var_a0 += 1;
    } while (var_v0 >= 0);
}
