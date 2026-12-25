#include "common.h"

void func_002158C8(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg0) + 0x14) = (s32) *(s32 *)((u8 *)(arg1) + 0);
    *(s32 *)((u8 *)(arg0) + 0x18) = (s32) *(s32 *)((u8 *)(arg1) + 4);
    *(s32 *)((u8 *)(arg0) + 0x1C) = (s32) *(s32 *)((u8 *)(arg1) + 8);
}

void func_002158E8(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x20) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void func_00215908(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x20)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x24)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x28)) = fparg2;
}
