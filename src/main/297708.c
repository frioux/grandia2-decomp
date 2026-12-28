#include "common.h"

extern s32 D_003F9FB0;

s32 func_00297708(s32, s32, s32);
s32 func_00297620(s32, s32, const char *, s32);
s32 func_00297708(s32 a0, s32 a1, s32 a2) {
    s32 temp_v0;

    temp_v0 = func_00297620(a0, a1, a2, 0x40);
    if (temp_v0 == 0) {
        D_003F9FB0 = 0xB;
    }
    return temp_v0;
}
