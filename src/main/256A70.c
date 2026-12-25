#include "common.h"

extern void func_00255878(void);
extern f32 D_002E6AE4;
extern f32 D_002E6AE8;

void func_00256A70(void) {
}

void func_00256A78(void) {
}

void func_00256A80(void) {
}

void func_00256A88(void) {
}

void func_00256A90(s32 unused, s32 value) {
    D_002E6AE4 = value / 255.0f;
    func_00255878();
}

void func_00256AB8(s32 unused, s32 value) {
    D_002E6AE8 = (255 - value) / 255.0f;
    func_00255878();
}
