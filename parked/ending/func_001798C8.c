#include "common.h"

extern u16 *D_00182880;

s32 func_001798C8(u16 *out, u16 *in) {
    u32 c = *in;
    u16 index;
    if (c >= 0x100) {
        index = (c & 0xFF) + (((((c & 0xF00) >> 8) + 1) * 0xD0) - 0x20);
    } else {
        index = c - 0x20;
    }
    *out = D_00182880[index];
    if ((*out) < 0x889F) {
        if (c) {
            index = 2;
        } else {
            index = 2;
        }
    } else
        if ((*out) < 0x989F) {
        index = 3;
    } else {
        index = 4;
    }
    return index;
}
