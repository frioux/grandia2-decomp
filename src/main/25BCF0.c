#include "common.h"

extern f32 njCos(s32);
extern f32 njSin(s32);

void njRotateCameraPositionX(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    temp_f20 = njSin(arg1);
    temp_f0 = njCos(arg1);
    temp_f2 = *((f32 *) (((u8 *) arg0) + 4));
    temp_f1 = *((f32 *) (((u8 *) arg0) + 8));
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((temp_f2 * temp_f0) - (temp_f1 * temp_f20));
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((temp_f2 * temp_f20) + (temp_f1 * temp_f0));
}
