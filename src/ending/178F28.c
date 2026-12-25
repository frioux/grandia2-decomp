#include "common.h"

extern s32 D_0017FA60;
extern s32 D_0017FA64;
extern s32 D_0017FA68;

s32 func_00178F28(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v1;
    (*((s32 (**)(s32, s32, s32, s32)) 0x100030))(D_0017FA64, arg0, D_0017FA60 + D_0017FA68, arg1);
    temp_v1 = D_0017FA68 + (*((s32 (**)(s32)) 0x100024))(D_0017FA64);
    temp_a1 = D_0017FA64;
    D_0017FA64 = temp_a1 + 1;
    D_0017FA68 = temp_v1;
    return temp_a1;
}
