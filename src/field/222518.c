#include "common.h"

extern s32 D_0023B270;

void func_00222518(s32 *arg0, f32 *arg1) {
    u8 *new_var3;
    s32 *new_var2;
    s32 *new_var4;
    u8 *new_var5;
    s32 *new_var;
  do { new_var = (new_var2 = &D_0023B270); } while (0);
    new_var3 = ((u8 *) new_var2) + 4;
    *arg1 = *((f32 *) new_var3);
    *arg0 = *(new_var4 = (s32 *) (new_var5 = ((u8 *) new_var) + 0xC));
}
