#include "common.h"

void func_001FACA8(void *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x3C);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x40);
}

void func_001FACC0(void *arg0, f32 fparg0, f32 fparg1) {
    *((f32 *) (((u8 *) arg0) + 0x34)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x38)) = fparg1;
}

void func_001FACD0(void *arg0, f32 fparg0, f32 fparg1) {
    *((f32 *) (((u8 *) arg0) + 0x1C)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x20)) = fparg1;
}

void LightSetPositionState(void *arg0, void *arg1) {
    void **new_var;
    u8 *new_var2;
    int temp_new;
    u8 *new_var3;
    new_var2 = (u8 *) arg1;
    new_var3 = new_var2;
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) (*((f32 *) (new_var3 + 0)));
    temp_new = new_var2 + 4;
    new_var2 = (u8 *) (arg1 + 4);
  do { *((f32 *) (((u8 *) arg0) + 8)) = (f32) (*((f32 *) temp_new)); } while (0);
    new_var = &arg0;
    *((f32 *) (((u8 *) (*new_var)) + 0xC)) = (f32) (*((f32 *) (new_var2 + 4)));
}
