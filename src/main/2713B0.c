#include "common.h"

void thVec4DotToW(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0xC) = (f32) ((*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8)) + (*(f32 *)((u8 *)(arg0) + 0xC) * *(f32 *)((u8 *)(arg1) + 0xC)));
}

void thVec4LengthSqToW(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;

    temp_f0 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    temp_f1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) ((temp_f0 * temp_f0) + (temp_f3 * temp_f3) + (temp_f2 * temp_f2) + (temp_f1 * temp_f1));
}

void thVec4LengthSqToWCopy(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;

    temp_f0 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    temp_f1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) ((temp_f0 * temp_f0) + (temp_f3 * temp_f3) + (temp_f2 * temp_f2) + (temp_f1 * temp_f1));
}

void thVec4DotToWCopy(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0xC) = (f32) ((*(f32 *)((u8 *)(arg0) + 0) * *(f32 *)((u8 *)(arg1) + 0)) + (*(f32 *)((u8 *)(arg0) + 4) * *(f32 *)((u8 *)(arg1) + 4)) + (*(f32 *)((u8 *)(arg0) + 8) * *(f32 *)((u8 *)(arg1) + 8)) + (*(f32 *)((u8 *)(arg0) + 0xC) * *(f32 *)((u8 *)(arg1) + 0xC)));
}
