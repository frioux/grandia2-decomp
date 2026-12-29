#include "common.h"

extern u32 pvrUnswizzle4BlockTable[];

s32 pvrUnswizzle4Block(u8 *dst, u8 *src) {
    u32 i, j, k;
    u32 pos, o = 0;
    u32 e;
    u8 c;

    for (i = 0; i < 4; i++) {
        pos = (i & 1) << 7;
        for (j = 0; j < 0x10; j++) {
            for (k = 0; k < 4; k++) {
                c = src[o++];
                e = pvrUnswizzle4BlockTable[pos++];
                if (e & 1) {
                    dst[e >> 1] = (dst[e >> 1] & 0xF) | ((c & 0xF) << 4);
                } else {
                    dst[e >> 1] = (dst[e >> 1] & 0xF0) | (c & 0xF);
                }
                e = pvrUnswizzle4BlockTable[pos++];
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

typedef struct {
    u8 bytes[0x20];
} Row;
typedef struct {
    u8 bytes[0x10];
} Half;
extern u32 pvrSwizzle4PageOrder[];
extern u32 pvrSwizzle4PageColumn[];
extern u32 pvrSwizzle4PageRow[];
extern void *memset(void *, s32, u32);
extern s32 pvrSwizzle4Block(u8 *, u8 *);

/* Put a page of 4 bit texels in the GS's order, one 32x16 block at a time. */
s32 pvrSwizzle4Page(s32 width, s32 height, u8 *in, u8 *out) {
    u8 block[0x100];
    u8 done[0x100];
    s32 columns = width / 32;
    s32 rows = height / 16;
    s32 y;
    s32 x;
    s32 i;
    s32 which;
    u8 *src;
    u8 *dst;
    u8 *to;
    u8 *from;
    s32 width64 = 0x40;
    s32 pitch = 0x100;

    memset(block, 0, 0x100);
    memset(done, 0, 0x100);
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            which = pvrSwizzle4PageOrder[y * columns + x];
            src = in + y * (width64 << 4) + x * 0x10;
            to = block;
            for (i = 0; i < 0x10; i++) {
                *(Half *) to = *(Half *) src;
                to += 0x10;
                src += 0x40;
            }
            pvrSwizzle4Block(block, done);
            dst = out + pvrSwizzle4PageRow[which] * (pitch << 3) + pvrSwizzle4PageColumn[which] * 0x20;
            from = done;
            for (i = 0; i < 8; i++) {
                *(Row *) dst = *(Row *) from;
                from += 0x20;
                dst += 0x100;
            }
        }
    }
    return 0;
}

extern s32 pvrUnswizzle4PageOrder[];
extern s32 pvrUnswizzle4PageRow[];
extern s32 pvrUnswizzle4PageColumn[];

/* The inverse of pvrSwizzle4Page. */
s32 pvrUnswizzle4Page(s32 width, s32 height, u8 *out, u8 *in) {
    u8 done[0x100];
    u8 block[0x100];
    s32 columns = width / 32;
    s32 rows = height / 16;
    s32 y;
    s32 x;
    s32 i;
    s32 which;
    u8 *src;
    u8 *dst;
    u8 *to;
    u8 *from;
    s32 pitch = 0x100;
    s32 width64 = 0x40;

    memset(done, 0, 0x100);
    memset(block, 0, 0x100);
    for (y = 0; y < rows; y++) {
        for (x = 0; x < columns; x++) {
            which = pvrUnswizzle4PageOrder[y * columns + x];
            src = in + pvrUnswizzle4PageRow[which] * (pitch << 3) + pvrUnswizzle4PageColumn[which] * 0x20;
            to = block;
            for (i = 0; i < 8; i++) {
                *(Row *) to = *(Row *) src;
                to += 0x20;
                src += 0x100;
            }
            pvrUnswizzle4Block(done, block);
            dst = out + (y * width64 + x) * 0x10;
            from = done;
            for (i = 0; i < 0x10; i++) {
                *(Half *) dst = *(Half *) from;
                from += 0x10;
                dst += 0x40;
            }
        }
    }
    return 0;
}
