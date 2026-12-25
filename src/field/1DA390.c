#include "common.h"

extern void func_001DA1E0(s32);

void func_001DA390(void *arg0) {
    int new_var;
    volatile long long pad;
    new_var = (*((s32 *) (((u8 *) arg0) + 0xC))) + 8;
    func_001DA1E0(new_var);
    asm("");
}
