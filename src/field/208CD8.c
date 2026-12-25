#include "common.h"

extern s32 D_0023A440;

void func_00208CD8(s32 arg0) {
    void *temp_a2;
    int new_var2;
    s32 *new_var;
    new_var = &arg0;
    new_var2 = D_0023A440 * 8;
    ;
    *((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_0023A440)) + new_var2))) + 8)) = 0;
    *((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_0023A440)) + new_var2))) + 4)) = *new_var;
    D_0023A440 += 1;
}
