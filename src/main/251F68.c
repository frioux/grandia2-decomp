#include "common.h"

extern void func_00254D90(s32);
extern s32 D_401E20;

void func_00251F68(void) {
}

void func_00251F70(void *arg0) {
    s8 *new_var;
    s32 *new_var3;
    void *new_var2;
    new_var = (s8 *) (((u8 *) arg0) + 0);
    if (arg0 != 0) {
        new_var3 = &D_401E20;
        new_var2 = arg0;
        func_00254D90(*((s32 *) (((u8 *) ((s32 *) (((u8 *) new_var3) - (-((*((s32 *) (((u8 *) new_var2) + 0xC))) * 0x7C))))) + 0x38)));
        *new_var = 0;
    }
}
