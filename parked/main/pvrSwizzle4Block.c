/* score 305, 33 rows differ: 240 bytes against the disc's 244. */
#include "common.h"

extern u32 pvrSwizzle4BlockTable[];

s32 pvrSwizzle4Block(u8 *src, u8 *dst) {
    u32 i, j, k;
    u32 pos, o = 0;
    u32 e;
    s32 lo, hi;

    for (i = 0; i < 4; i++) {
        pos = (i & 1) << 7;
        for (j = 0; j < 0x10; j++) {
            for (k = 0; k < 4; k++) {
                e = pvrSwizzle4BlockTable[pos++];
                if (e & 1) {
                    lo = src[e >> 1] >> 4;
                } else {
                    lo = src[e >> 1] & 0xF;
                }
                e = pvrSwizzle4BlockTable[pos++];
                if (e & 1) {
                    hi = src[e >> 1] & 0xF0;
                } else {
                    hi = (src[e >> 1] & 0xF) << 4;
                }
                dst[o++] = lo | hi;
            }
        }
        src += 0x40;
    }
    return 0;
}
