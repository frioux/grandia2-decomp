/* score 395, 14 rows differ: same size, different instructions. */
#include "common.h"

void func_00251D88(u8 *dst, const u8 *src) {
    u8 *end = dst + (u32)((src[0] << 24) | (src[1] << 16) | (src[2] << 8) | src[3]);
    const u8 *in = src + 4;
    s32 bits = 0;
    s32 control;

    while (dst < end) {
        s32 value;

        if (--bits <= 0) {
            control = *in++;
            bits = 8;
        }
        value = *in++;
        if (control & 1) {
            u8 *from = dst - (value >> 2) - 1;
            s32 length = (value & 3) + 2;

            do {
                *dst++ = *from++;
            } while (--length > 0);
        } else {
            *dst++ = value;
        }
        control >>= 1;
    }
}

