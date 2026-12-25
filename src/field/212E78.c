#include "common.h"

extern u8 D_00239DBC[];
extern u8 D_00239DC8[];
extern f32 D_00239E30;

u8 *func_00212E78(void) {
    return D_00239DBC;
}

u8 *func_00212E88(void) {
    return D_00239DC8;
}

void func_00212E98(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_a0;

    if (*(s32 *)((u8 *)(arg0) + 8) & 0x200) {
        temp_a0 = *(s16 *)((u8 *)(arg0) + 0x1C);
        if (temp_a0 >= 0x33) {
            temp_f1 = *(f32 *)((u8 *)(arg1) + 0x50);
            *(f32 *)((u8 *)(arg1) + 0x50) = (f32) (temp_f1 + (temp_f1 * 0.02f));
        }
        if (temp_a0 < -0x32) {
            temp_f1_2 = *(f32 *)((u8 *)(arg1) + 0x50);
            *(f32 *)((u8 *)(arg1) + 0x50) = (f32) (temp_f1_2 - (temp_f1_2 * 0.02f));
        }
    }
}

f32 func_00212F00(s32 arg0) {
    f32 temp_f20;

    temp_f20 = D_00239E30 * 0.5f;
    return temp_f20 * (*(f32 (**)(s32))0x100A60)(0x4000 - (arg0 >> 1));
}
