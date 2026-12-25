#include "common.h"

extern s32 D_00238FC0;

void func_001E3ED8(void *arg0) {
    s32 (*temp_v0)();
    s32 *new_var;
    new_var = (s32 *) (((*((s16 *) (((u8 *) arg0) + 0x18))) * 4) + ((u8 *) (&D_00238FC0)));
    if (arg0) {
        temp_v0 = *new_var;
    } else {
        temp_v0 = *new_var;
    }
    if (temp_v0 != 0) {
        temp_v0();
    }
}
