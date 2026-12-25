#include "common.h"

extern s32 func_0019FA00(s32, s32 *, s32, s32);
extern s32 func_001A3138();
extern s32 func_001A3EB8();
extern s32 func_001BD380();
extern s32 func_001BD3F0(s32, s32, s32);
extern s32 D_00238778;
extern s32 D_002397D8;

void func_001AB5B0(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s0 = 0;
    func_001A3138();
    func_001BD380();
    func_001BD3F0(4, 0x10, 1);
    var_s1 = &D_00238778;
    do {
        func_0019FA00(*var_s1, &D_002397D8, var_s0, 0x100);
        var_s0 += 1;
        var_s1 += 1;
    } while (var_s0 < 8);
    func_001A3EB8();
}
