#include "common.h"

void func_0022FA18(void *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x3C);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x40);
}

void func_0022FA30(void *arg0, f32 fparg0, f32 fparg1) {
    *((f32 *) (((u8 *) arg0) + 0x34)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x38)) = fparg1;
}

void func_0022FA40(void *arg0, f32 fparg0, f32 fparg1) {
    *((f32 *) (((u8 *) arg0) + 0x1C)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x20)) = fparg1;
}
