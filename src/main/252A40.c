#include "common.h"

extern void func_00252888();
extern void func_00254C20(s32, s32, s32, s32);
extern s32 func_00297FD8(s32, s32);
extern s32 D_0040A290;

void func_00252A40(void) {
}

void func_00252A48(void) {
}

void func_00252A50(void) {
}

void func_00252A58(void) {
}

void func_00252A60(void) {
}

s32 func_00252A68(s32 arg0) {
    s32 var_s0;

    func_00252888();
    D_0040A290 = arg0;
    var_s0 = func_00297FD8(arg0, 0);
    if (var_s0 != 0) {
        var_s0 = -1;
        func_00254C20(arg0, 3, -1, 0);
    }
    return var_s0;
}
