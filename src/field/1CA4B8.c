#include "common.h"

extern f32 VuVecDot();
extern f32 InvSqrt(f32);

void VecRotateQuarterDirPartyModel(void *arg0) {
    f32 temp_f0;

    temp_f0 = -*(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0);
    *(f32 *)((u8 *)(arg0) + 0) = temp_f0;
}

void VecNormalizeDirPartyModel(void *arg0) {
    f32 temp_f0;
    temp_f0 = InvSqrt(VuVecDot(arg0, arg0));
    *((f32 *) (((u8 *) arg0) + 0)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((*((f32 *) (((u8 *) arg0) + 4))) * temp_f0);
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((*((f32 *) (((u8 *) arg0) + 8))) * temp_f0);
}
