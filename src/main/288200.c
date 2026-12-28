#include "common.h"

extern u32 D_003F8BA0;
extern u32 D_003F8CC0;

void func_00288D20(u32, s32);
void func_00288200(s32, s32, s32);
void func_00288200(s32 arg0, s32 arg1, s32 arg2) {
    s32 size = (arg2 + 0x13) / 16 * 16;
    D_003F8BA0 = arg1;
    D_003F8CC0 = size;
    func_00288D20(arg1, size);
}
