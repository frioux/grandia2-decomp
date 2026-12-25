#include "common.h"

extern void func_00274610(void);
extern s32 func_00272B68(s32, s32);

void func_0025B6A8(void) {
    func_00274610();
}

s32 func_0025B6B0(s32 a) {
    return func_00272B68(a, 0) != 0 ? 1 : -1;
}
