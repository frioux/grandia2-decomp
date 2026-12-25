#include "common.h"

extern void *func_00216C98();

void func_0019AFC8(s32 arg0, s32 arg1, s32 arg2) {
    s32 new_var2;
    int new_var;
    void *temp_v0_2;
    if (arg0 != 0) {
        new_var = 4;
        new_var2 = arg2;
        if (new_var2 != 0) {
            temp_v0_2 = func_00216C98();
            if (temp_v0_2 != 0) {
                *((s32 *) (((u8 *) temp_v0_2) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v0_2) + 4))) & 0xFFFFFFF7);
            }
        } else {
            temp_v0_2 = func_00216C98();
            if (temp_v0_2 != 0) {
                *((s32 *) (((u8 *) temp_v0_2) + new_var)) = (s32) ((*((s32 *) (((u8 *) temp_v0_2) + new_var))) | 8);
            }
        }
    }
}
