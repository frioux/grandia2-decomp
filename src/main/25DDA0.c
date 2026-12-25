#include "common.h"

extern f32 D_002E75B0[];
extern f32 D_002E75C0[];
extern f32 D_002E75D0[];
extern f32 D_002E75E0[];

void func_0025DDA0(s32 index, f32 value) {
    D_002E75B0[index - 1] = value;
}

void func_0025DDC0(s32 index, f32 x, f32 y, f32 z) {
    D_002E75C0[index - 1] = x;
    D_002E75D0[index - 1] = y;
    D_002E75E0[index - 1] = z;
}
