#include "common.h"

extern u8 D_00100624[];
extern u8 D_0010062C[];
extern u8 D_00100A24[];
extern s32 func_01712968(s32);

void func_01713138(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x1e40);
    if (*(s32 *)v4) {
        (*(s32 (**)(s32))D_00100A24)(3);
        (*(s32 (**)(s32))D_0010062C)(1);
        func_01712968(v4);
        (*(s32 (**)(void))D_00100624)();
    }
}
