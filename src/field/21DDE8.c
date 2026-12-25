#include "common.h"

void func_0021DDE8(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void func_0021DDF0(void *arg0, s32 *arg1) {
    *arg1 = (s32) *(u8 *)((u8 *)(arg0) + 0x36);
}

void func_0021DE00(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void func_0021DE20(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x14)) = fparg2;
}
