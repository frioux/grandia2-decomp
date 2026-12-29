#include "common.h"

extern void pvrUnpackColor16(u16, u8 *, u8 *, u8 *, u8 *, u16);
extern void scePrintf(char *, ...);
extern char D_003FE190[];

/* Turn a palette into the order and format the graphics chip wants. */
s32 pvpConv(void *src, u16 format, u16 count, u32 *out) {
    u8 c[4];
    u16 *src16;
    u8 *src32;
    s32 i;
    s32 j;
    switch ((u16) (format & 0xFF)) {
        case 0:
        case 1:
        case 2:
            src16 = src;
            break;
        case 6:
            src32 = src;
            break;
        default:
            scePrintf(D_003FE190, format);
            for (;;) {
        }
    }
    for (i = 0; i < count; i++) {
        j = i;
        if (count > 16) {
            {
                s32 lo = i & 7;
                s32 hi = (i << 1) & 0x10;

                j = (hi + lo) + (((i >> 1) & 8) + (((i >> 1) & 0xF0) << 1));
            }
        }
        switch ((u16)(format & 0xFF)) {
            case 0:
            case 1:
            case 2:
                pvrUnpackColor16(src16[i], &c[0], &c[1], &c[2], &c[3], format);
                out[j] = ((c[3] << 24) | (c[1] << 8)) | (c[0] | (c[2] << 16));
                break;
            case 6: {
                u8 b = src32[(i * 4) + 2];
                u8 r;
                u8 g;
                c[0] = b;
                r = src32[(i * 4) + 0];
                g = src32[(i * 4) + 1];
                c[2] = r;
                c[1] = g;
                c[3] = src32[(i * 4) + 3] >> 1;
            }
                out[j] = (((c[3] << 24) | (c[2] << 16)) | (c[1] << 8)) | c[0];
                break;
        }
    }
    return 1;
}

extern u32 pvrSwizzle4BlockTable[];

s32 pvrSwizzle4Block(u8 *src, u8 *dst) {
    u32 i, j, k;
    u32 pos, o = 0;
    u32 e;
    s32 v, out;

    for (i = 0; i < 4; i++) {
        pos = (i & 1) << 7;
        for (j = 0; j < 0x10; j++) {
            for (k = 0; k < 4; k++) {
                e = pvrSwizzle4BlockTable[pos++];
                if (e & 1) {
                    v = src[e >> 1] >> 4;
                } else {
                    v = src[e >> 1] & 0xF;
                }
                out = v;
                e = pvrSwizzle4BlockTable[pos++];
                if (e & 1) {
                    v = src[e >> 1] & 0xF0;
                } else {
                    v = (src[e >> 1] & 0xF) << 4;
                }
                dst[o++] = out | v;
            }
        }
        src += 0x40;
    }
    return 0;
}
