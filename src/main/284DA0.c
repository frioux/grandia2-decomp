#include "common.h"

extern void func_002990F0(s64, s64);

s32 func_00284DA0(void *arg0) {
    s64 temp_a0;

    temp_a0 = *(s64 *)((u8 *)(arg0) + 8);
    func_002990F0(temp_a0, temp_a0);
    return 0;
}
