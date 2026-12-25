#include "common.h"

u32 func_0015F8C8(u8 *p, s32 offset) {
    u32 value = 0;

    if (p != 0) {
        p += offset;
        value = (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
    }
    return value;
}
