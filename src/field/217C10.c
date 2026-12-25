#include "common.h"

void func_00217C10(void *arg0, f32 *arg1) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x10);
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x14);
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x18);
}

void func_00217C30(void *arg0, f32 fparg0, f32 fparg1) {
    *((f32 *) (((u8 *) arg0) + 0x3C)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x40)) = fparg1;
}
