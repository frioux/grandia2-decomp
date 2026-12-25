#include "common.h"

extern void func_002694E8(void *);
extern void func_0026A298(s32);
extern s32 D_00BB8AF8;

void func_0026A308(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 8));
    if (temp_a0 != 0) {
        func_0026A298(temp_a0);
    }
    func_002694E8(arg0);
    D_00BB8AF8 -= 1;
}
