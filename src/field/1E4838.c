#include "common.h"

extern s32 func_0020DD80();
extern void *func_00216C98(s32, u8);

void func_001E4838(void *arg0) {
    s32 temp_v0;
    u8 *new_var;
    void *temp_v0_3;
    u8 *temp_new;
    temp_new = (u8 *) (((u8 *) arg0) + 0x20);
    temp_v0 = func_0020DD80(*temp_new);
    if (temp_v0 != 0) {
        new_var = (u8 *) (arg0 + 0x20);
        if ((*((u8 *) (new_var + 1))) != 0) {
            temp_v0_3 = func_00216C98(temp_v0, *((u8 *) (new_var + 1)));
            *((s32 *) (((u8 *) temp_v0_3) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v0_3) + 4))) & 0xFFFFFFFD);
        }
    }
}
