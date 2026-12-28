/* score 335 - same size, register allocation and instruction order differ */
#include "common.h"

void func_00232078(u8 *p, s32 size) {
    s32 n = (u32)p & 3;
    u32 *w;
    u32 *end;
    s32 i;
    s32 words;

    if (n > 0) {
        for (i = 0; i < n; i++) {
            p[i] = 0;
        }
    }
    size -= n;
    w = (u32 *)(p + n);
    words = size >> 2;
    end = w + words;
    while (w < end) {
        *w++ = 0;
    }
    n = size & 3;
    if (n > 0) {
        for (i = 0; i < n; i++) {
            p[i] = 0;
        }
    }
}
