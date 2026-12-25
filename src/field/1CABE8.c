#include "common.h"

void func_001CABE8(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg0) + 0x14) = (s32) *(s32 *)((u8 *)(arg1) + 0);
    *(s32 *)((u8 *)(arg0) + 0x18) = (s32) *(s32 *)((u8 *)(arg1) + 4);
    *(s32 *)((u8 *)(arg0) + 0x1C) = (s32) *(s32 *)((u8 *)(arg1) + 8);
}

void func_001CAC08(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0x20) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x24) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x28) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}
