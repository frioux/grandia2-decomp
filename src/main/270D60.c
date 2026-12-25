#include "common.h"

extern void func_00270AE0(s32);
extern void **D_00BBB30C;

void func_00270D60(void) {
    void *temp_v0;
    void *var_s0;

    var_s0 = *D_00BBB30C;
    do {
        if ((*(s32 *)((u8 *)(var_s0) + 0xC)) & 0x80000000) {
            func_00270AE0((*(s32 *)((u8 *)(var_s0) + 8)));
        }
        temp_v0 = (*(void **)((u8 *)(var_s0) + 0));
        var_s0 = temp_v0;
    } while (temp_v0 != 0);
}
