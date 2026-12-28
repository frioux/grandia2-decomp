#include "common.h"

extern f32 FieldVecDot();
extern f32 FieldInvSqrt(f32);

void func_00208400(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void FieldVecNormalize(void *arg0) {
    f32 temp_f0;
    temp_f0 = FieldInvSqrt(FieldVecDot(arg0, arg0));
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((*((f32 *) (((u8 *) arg0) + 8))) * temp_f0);
}
