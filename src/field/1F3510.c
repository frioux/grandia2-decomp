#include "common.h"

void func_001F3510(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;

    temp_f21 = (*(f32 (**)(s32))0x100598)(arg1);
    temp_f21_2 = (temp_f21 * (*(f32 *)((u8 *)(arg0) + 0))) - ((*(f32 (**)(s32))0x100A44)(arg1) * (*(f32 *)((u8 *)(arg0) + 8)));
    temp_f20 = (*(f32 (**)(s32))0x100A44)(arg1);
    temp_f0 = (*(f32 (**)(s32))0x100598)(arg1);
    temp_f20_2 = temp_f20 * (*(f32 *)((u8 *)(arg0) + 0));
    (*(f32 *)((u8 *)(arg0) + 0)) = temp_f21_2;
    (*(f32 *)((u8 *)(arg0) + 8)) = (f32) -(temp_f20_2 + (temp_f0 * (*(f32 *)((u8 *)(arg0) + 8))));
}
