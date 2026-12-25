#include "common.h"

void func_00178408(f32 *dst, f32 *src) {
    *dst++ = *src++;
    dst[0] = src[0];
    dst[1] = src[1];
}

void func_00178430(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}
