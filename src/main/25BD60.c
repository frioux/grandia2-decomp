#include "common.h"

extern char D_003FCDB8[];
extern void scePrintf(char *);
extern f32 njCos(s32);
extern f32 njSin(s32);

void njRotateCameraPositionXYZ(void) {
    scePrintf(D_003FCDB8);
}

void njRotateCameraPositionY(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;

    temp_f20 = njSin(arg1);
    temp_f0 = njCos(arg1);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 0) = (f32) ((temp_f3 * temp_f0) + (temp_f2 * temp_f20));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (-(temp_f3 * temp_f20) + (temp_f2 * temp_f0));
}
