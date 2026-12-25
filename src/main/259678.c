#include "common.h"

extern s32 D_002E6E34;

void func_00259678(s32 value) {
    D_002E6E34 = value;
}

void func_00259688(void) {
}

f32 func_00259690(void *arg0, void *arg1) {
    return (*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8));
}
