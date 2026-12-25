#include "common.h"

extern s32 D_00187AB8;
extern s32 D_00187ABC;
extern s32 D_00187AC0;

s32 func_001796C8(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v1;
    (*((s32 (**)(s32, s32, s32, s32)) 0x100030))(D_00187ABC, arg0, D_00187AB8 + D_00187AC0, arg1);
    temp_v1 = D_00187AC0 + (*((s32 (**)(s32)) 0x100024))(D_00187ABC);
    temp_a1 = D_00187ABC;
    D_00187ABC = temp_a1 + 1;
    D_00187AC0 = temp_v1;
    return temp_a1;
}
