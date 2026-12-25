#include "common.h"

extern s32 D_002E4EE8;

void func_00251378(s16 x, s16 y, u32 *trigger, u32 *held) {
    if ((u16)(x + 0x80) >= 0x100) {
        x = 0;
    }
    if ((u16)(y + 0x80) >= 0x100) {
        y = 0;
    }
    if (x > 0x40) {
        *held |= 0x80;
    }
    if (x < -0x40) {
        *held |= 0x40;
    }
    if (y > 0x40) {
        *held |= 0x20;
    }
    if (y < -0x40) {
        *held |= 0x10;
    }
    *trigger = *held & ~D_002E4EE8;
    D_002E4EE8 = *held;
}
