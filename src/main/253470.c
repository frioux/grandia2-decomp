#include "common.h"

extern void func_00254C20(s32, s32, s32, s32);
extern s32 D_002E6530;

void func_00253470(void) {
}

s32 func_00253478(s32 arg0) {
    s32 var_v0;
    void *temp_v1;
    temp_v1 = (s32 *) (((u8 *) (&D_002E6530)) + (arg0 << 5));
    var_v0 = -0xFF;
    if ((*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_002E6530)) + (arg0 << 5)))) + 0xC))) == 2) {
        if ((*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_002E6530)) + (arg0 << 5)))) + 0x14))) != 0) {
            func_00254C20(arg0, 0x12, 0x41, 0);
            func_00254C20(arg0, 1, 0, 0);
            return 0;
        }
        func_00254C20(arg0, 0x12, 0x41, 0);
        func_00254C20(arg0, 1, -0xFD, 0);
        var_v0 = -0xFD;
        return var_v0;
    }
    return var_v0;
}
