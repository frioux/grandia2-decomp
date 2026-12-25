#include "common.h"

extern u8 *D_00236E24; /* command or character being read */

/* Reads a character of one or two bytes; returns how many. */
s32 MsgReadChar(u16 *out) {
    s32 length = 1;
    u8 *p = D_00236E24;
    u16 c = *p++;

    *out = c;
    if (c >= 0x20 && *p >= 0xF0) {
        *out = c | (*p++ << 8);
        length = 2;
    }
    D_00236E24 = p;
    return length;
}
