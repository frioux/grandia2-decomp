#include "common.h"

void func_0028CB20(u32);
void func_0028CDA0(void);
void func_0028C6D8(void);
u32 func_0028C9E8(s32);
void func_0028CDA0(void) {
    s32 n;

    func_0028C6D8();
    n = -(*(volatile s32 *)0x10002020 & 7) & 7;
    if (n != 0) {
        func_0028CB20(n);
    }
    while (func_0028C9E8(0x18) != 1) {
        func_0028CB20(8);
    }
}
