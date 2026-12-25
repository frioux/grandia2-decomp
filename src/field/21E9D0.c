#include "common.h"

extern s32 func_00216C98();
extern s32 *func_0021E8B0(s32);
extern void func_0021E900(s32 *);
extern void func_0021EAC8(s32 *);
extern s32 *D_0023B140;

void func_0021E9D0(s32 arg0, s32 arg1, void *arg2) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    temp_v0 = func_00216C98();
    if (temp_v0 != 0) {
        temp_v0_2 = func_0021E8B0(temp_v0);
        if (temp_v0_2 != 0) {
            temp_v1 = (*temp_v0_2) - 1;
            *((s32 *) (((u8 *) arg2) + 0x7C)) = 0;
            *temp_v0_2 = temp_v1;
            *((u16 *) (((u8 *) arg2) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg2) + 0x32))) & 0xFF7F);
            if (temp_v1 == 0) {
                func_0021E900(temp_v0_2);
            }
        }
    }
}

void func_0021EA40(void) {
    s32 *temp_a0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    (*((s32 (**)()) 0x10087C))();
    temp_v1 = *D_0023B140;
    if (temp_v1 > 0) {
        var_s1 = 4;
        var_s0 = temp_v1;
        do {
            temp_a0 = (s32 *) (((u8 *) D_0023B140) + var_s1);
            if ((*temp_a0) != 0) {
                func_0021EAC8(temp_a0);
            }
            var_s1 += 0x4C;
            var_s0 -= 1;
        }
        while (var_s0 != 0);
    }
    (*((s32 (**)()) 0x10080C))();
}
