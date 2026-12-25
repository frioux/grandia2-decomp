#include "common.h"
#include "battle.h"

extern void func_0011A2C8(u8 *, s32);

void func_0011E0F0(u8 *p, s32 value) {
    if (*(s32 *)(p + 0x134) > 0) {
        *(f32 *)(p + 0x3C) = 0.5f;
        *(s32 *)(p + 0xEC) = value;
        func_0011A2C8(p, 0x7F);
    }
}
