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
    s32 result;

    func_00252888();
    D_0040A290 = arg0;
    result = func_00297FD8(arg0, 0);
    if (result != 0) {
        result = -1;
        func_00254C20(arg0, 3, -1, 0);
    }
    return result;
}
