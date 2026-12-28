#include "common.h"

extern f32 func_00214760();
extern f32 func_00214870(f32);

void VecRotateQuarterDirC(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeDirC(void *arg0) {
    f32 temp_f0;
    temp_f0 = func_00214870(func_00214760(arg0, arg0));
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((*((f32 *) (((u8 *) arg0) + 8))) * temp_f0);
}
