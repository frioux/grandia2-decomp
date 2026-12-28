/* score 1045 - same size, register allocation and instruction order differ */
#include "common.h"

void func_00234850(u8 *dst, u8 *src) {
    u8 *end = dst + ((src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3]);
    u8 *from;
    s32 bits = 0;
    u32 flags;
    s32 c;
    s32 n;

    src += 4;
    while (dst < end) {
        if (--bits <= 0) {
            flags = *src++;
            bits = 8;
        }
        c = *src++;
        if (flags & 1) {
            n = (c & 3) + 2;
            from = dst - (c >> 2) - 1;
            do {
                *dst++ = *from++;
            } while (--n > 0);
        } else {
            *dst++ = c;
        }
        flags >>= 1;
    }
}
