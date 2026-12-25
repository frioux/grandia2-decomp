#include "common.h"
extern void func_00185998(s32, s32, s32);
extern void (**D_0018CA5C)(void);

void func_00185F80(s32 a, s32 b) {
    func_00185998(a, b, 1);
}

void func_00185F88(void) {
}

void func_00185F90(void) {
}

void func_00185F98(void) {
    while (*D_0018CA5C != 0) {
        ++D_0018CA5C;
        (*(D_0018CA5C - 1))();
    }
}
