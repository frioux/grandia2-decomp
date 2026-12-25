#include "common.h"

void func_001E75B0(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x2C) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C) * *(f32 *)((u8 *)(arg1) + 8));
}

void func_001E75E8(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) (*(f32 *)((u8 *)(arg0) + 0x24) * fparg0);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) (*(f32 *)((u8 *)(arg0) + 0x28) * fparg1);
    *(f32 *)((u8 *)(arg0) + 0x2C) = (f32) (*(f32 *)((u8 *)(arg0) + 0x2C) * fparg2);
}

void func_001E7610(void *arg0, s16 arg1, f32 fparg0) {
    *((s16 *) (((u8 *) arg0) + 0x38)) = arg1;
    *((f32 *) (((u8 *) arg0) + 0x40)) = fparg0;
}
