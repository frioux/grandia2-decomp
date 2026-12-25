#include "common.h"

extern char D_003FCDB8[];
extern void func_002A6A80(char *);
extern f32 func_00257DD0(s32);
extern f32 func_0025D528(s32);

void njRotateCameraPositionXYZ(void) {
    func_002A6A80(D_003FCDB8);
}

void func_0025BD70(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;

    temp_f20 = func_0025D528(arg1);
    temp_f0 = func_00257DD0(arg1);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 0) = (f32) ((temp_f3 * temp_f0) + (temp_f2 * temp_f20));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (-(temp_f3 * temp_f20) + (temp_f2 * temp_f0));
}
