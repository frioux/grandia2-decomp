#include "common.h"

extern f32 func_00257DD0(s32);
extern f32 func_0025D528(s32);

void func_0025BCF0(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    temp_f20 = func_0025D528(arg1);
    temp_f0 = func_00257DD0(arg1);
    temp_f2 = *((f32 *) (((u8 *) arg0) + 4));
    temp_f1 = *((f32 *) (((u8 *) arg0) + 8));
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((temp_f2 * temp_f0) - (temp_f1 * temp_f20));
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((temp_f2 * temp_f20) + (temp_f1 * temp_f0));
}
