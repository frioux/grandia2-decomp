#pragma oldas
#include "common.h"

extern void func_00231788(s32, s32, s32, s32);

void func_00231718(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ones = arg2 % 10;

    func_00231788(arg0, arg1, arg2 / 10, arg3);
    func_00231788(arg0 + 0x1F, arg1, ones, arg3);
}
