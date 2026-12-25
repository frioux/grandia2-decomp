#include "common.h"

f32 func_00185E88(void *arg0, void *arg1) {
    return (*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8)) + (*(f32 *)((u8 *)(arg0) + 0xC) * *(f32 *)((u8 *)(arg1) + 0xC));
}

void func_00185EC8(s32 arg0, f32 *arg1, f32 *arg2) {
    f32 temp_f20;

    temp_f20 = (f32) arg0 * 6.283184f * 0.000015258789f;
    *arg1 = (*(f32 (**)(f32))0x101978)(temp_f20);
    *arg2 = (*(f32 (**)(f32))0x10192C)(temp_f20);
}

f32 func_00185F48(void) {
    return 1.0f / (*(f32 (**)(void))0x101994)();
}
