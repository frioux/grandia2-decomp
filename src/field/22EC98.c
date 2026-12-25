#include "common.h"

void func_0022EC98(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg1) + 0) = (s32) *(s32 *)((u8 *)(arg0) + 0x14);
    *(s32 *)((u8 *)(arg1) + 4) = (s32) *(s32 *)((u8 *)(arg0) + 0x18);
    *(s32 *)((u8 *)(arg1) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0x1C);
}

void func_0022ECB8(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0x20);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x24);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x28);
}

void func_0022ECD8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x20);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x24);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x28);
}

void func_0022ECF8(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + *(f32 *)((u8 *)(arg1) + 8));
}

void func_0022ED30(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + fparg0);
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + fparg1);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + fparg2);
}
