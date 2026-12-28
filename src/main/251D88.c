#include "common.h"

void func_00251D88(u8 *dst, u8 *src) {
    s32 size = (((src[0] << 24) | (src[1] << 16)) | (src[2] << 8)) | ((unsigned long long) src[3]);
    u8 *in = src + 4;
    u8 *start = dst;
    u8 *from;
    int new_var;
    s32 bits = 0;
    s32 flags;
    s32 c;
    s32 n;
    while (dst < start + size) {
        if ((--bits) <= 0) {
            flags = *(in++);
            bits = 8;
        }
        c = *(in++);
        if (flags & 1) {
            n = (c & 3) + 2;
            new_var = 0;
            from = (dst - (c >> 2)) - 1;
            do {
                *(dst++) = *(from++);
            }
            while ((--n) > new_var);
        } else {
            *(dst++) = c;
        }
        flags >>= 1;
    }
}
