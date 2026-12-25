#include "common.h"

extern u64 D_0040FC00[];

void func_0025FF40(u8 r, u8 g, u8 b, u8 a) {
    u64 c = (u64)r | ((u64)0xFE00 << 14 << 32) | ((u64)b << 16) | ((u64)g << 8) | ((u64)a << 24);

    D_0040FC00[30] = c;
    D_0040FC00[-128] = c;
}

