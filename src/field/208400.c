#include "common.h"

void func_00208400(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}
