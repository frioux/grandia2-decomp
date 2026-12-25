#include "common.h"

extern s32 func_00208AE0(s32);
extern s32 func_0020E648();
extern s32 func_0020E680(s32);
extern s32 D_0023AD4C;
extern s32 D_00248F70;

void func_0020E700(void) {
    s32 temp_v0;

    func_0020E648();
    temp_v0 = func_00208AE0(0x10000);
    func_0020E680(temp_v0);
    D_0023AD4C = temp_v0 + 0xFF00;
}

s32 func_0020E748(void) {
    return D_00248F70;
}
