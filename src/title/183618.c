#include "common.h"

extern s32 D_0018C9B0;
extern f32 D_0018C9A0;
extern f32 D_0018C9A4;

s32 *func_00183618(void) {
    return &D_0018C9B0;
}

void func_00183628(f32 value) {
    D_0018C9A0 = value;
}

f32 func_00183638(void) {
    return D_0018C9A0;
}

void func_00183648(f32 value) {
    D_0018C9A4 = value;
}

f32 func_00183658(void) {
    return D_0018C9A4;
}
