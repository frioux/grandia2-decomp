#include "common.h"

extern f32 func_0026AA10(f32);

void func_0026AAD0(void *arg0, s32 arg1) {
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0;
    if (arg1 > 0) {
        var_s1 = arg1;
        do {
            var_s1 -= 1;
            *(f32 *)((u8 *)(var_s0) + 8) = func_0026AA10(*(f32 *)((u8 *)(var_s0) + 8));
            var_s0 += 0x10;
        } while (var_s1 != 0);
    }
}
