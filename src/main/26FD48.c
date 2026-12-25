#include "common.h"

extern u32 D_002E7B30[];

s32 func_0026FD48(u8 *dst, u8 *src) {
    u32 i, j, k;
    u32 pos, o = 0;
    u32 e;
    u8 c;

    for (i = 0; i < 4; i++) {
        pos = (i & 1) << 7;
        for (j = 0; j < 0x10; j++) {
            for (k = 0; k < 4; k++) {
                c = src[o++];
                e = D_002E7B30[pos++];
                if (e & 1) {
                    dst[e >> 1] = (dst[e >> 1] & 0xF) | ((c & 0xF) << 4);
                } else {
                    dst[e >> 1] = (dst[e >> 1] & 0xF0) | (c & 0xF);
                }
                e = D_002E7B30[pos++];
                if (e & 1) {
                    dst[e >> 1] = (dst[e >> 1] & 0xF) | (c & 0xF0);
                } else {
                    dst[e >> 1] = (dst[e >> 1] & 0xF0) | (c >> 4);
                }
            }
        }
        dst += 0x40;
    }
    return 0;
}
