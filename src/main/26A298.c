#include "common.h"

extern void func_00269518(void *);
extern void func_00269F80(s32);
extern s32 D_00B891A8;
extern void *D_00B891AC;

void func_0026A298(void *arg0) {
    s32 temp_a0;
    void *temp_a0_2;

    temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x24));
    if (temp_a0 != -1) {
        func_00269F80(temp_a0);
    }
    temp_a0_2 = (*(void **)((u8 *)(arg0) + 0x2C));
    if (temp_a0_2 != 0) {
        func_0026A298(temp_a0_2);
    }
    func_00269518(arg0);
    D_00B891AC = arg0;
    D_00B891A8 -= 1;
}
