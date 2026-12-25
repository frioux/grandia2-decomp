#include "common.h"

extern void func_0011A2C8(void *, s32);
extern s32 func_0015AC90(s32);
extern s32 func_0015B810(void *, s32);

s32 func_0015BD28(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_0015AC90(0x80);
    if ((temp_v0 != 0) && (func_0015B810(arg0, 0xF) != 0)) {
        *(s32 *)((u8 *)(arg0) + 0x58) = (s32) (temp_v0 & 0xF);
        func_0011A2C8(arg0, 0xA0);
        return 1;
    }
    return 0;
}
