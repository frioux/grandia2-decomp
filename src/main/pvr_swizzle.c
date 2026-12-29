/* The GS's swizzled 4-bit texture layout. */
#include "common.h"

typedef struct {
    u8 bytes[0x20];
} Row;

typedef struct {
    u8 bytes[0x10];
} Half;

struct _reent {
    s32 pad[3];
    void *errors;
};

extern void pvrUnpackColor16(u16, u8 *, u8 *, u8 *, u8 *, u16);
extern void scePrintf(char *, ...);
extern char D_003FE190[];
extern u32 pvrSwizzle4BlockTable[];
extern u32 pvrUnswizzle4BlockTable[];
extern u32 pvrSwizzle4PageOrder[];
extern u32 pvrSwizzle4PageColumn[];
extern u32 pvrSwizzle4PageRow[];
extern void *memset(void *, s32, u32);
void *memset(void *, int, u32);
extern s32 pvrUnswizzle4PageOrder[];
extern s32 pvrUnswizzle4PageRow[];
extern s32 pvrUnswizzle4PageColumn[];
extern struct _reent *_impure_ptr;
extern char D_003FE1C8[];
void fprintf(void *, const char *, ...);
void *memcpy(void *, const void *, u32);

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

/* the inverse of pvrUnswizzle4: put the blocks of a texture back in order */
s32 pvrSwizzle4(s32 width, s32 height, u8 *src, u8 *dst) {
    u8 page[0x2000];
    u8 work[0x2000];
    s32 ny;
    s32 lines;
    s32 rows;
    s32 pitchOut;
    s32 pitchIn;
    s32 nx;
    s32 x;
    s32 i;
    u8 *p;
    u8 *q;
    s32 last;
    s32 y;
    for (y = 0; y < 11; y++) {
        if (width == (0x400 >> y)) {
            break;
        }
    }
    if (y == 11) {
        goto bad;
    }
    memset(page, 0, 0x2000);
    memset(work, 0, 0x2000);
    for (y = 0; y < 11; y++) {
        if (height == (0x400 >> y)) {
            break;
        }
    }
    if (y == 11) {
        bad:
        fprintf(_impure_ptr->errors, D_003FE1C8);
        return -1;
    }
    nx = ((width - 1) / 128) + 1;
    last = ((height - 1) / 128) + 1;
    ny = last;
    if (nx == 1) {
        pitchOut = width / 2;
        rows = width / 4;
    } else {
        pitchOut = 0x40;
        rows = 0x20;
    }
    if (ny == 1) {
        lines = height;
        pitchIn = height << 1;
    } else {
        pitchIn = 0x100;
        lines = 0x80;
    }
    for (y = 0; y < ny; y++) {
        for (x = 0; x < nx; x++) {
            p = (src + ((pitchOut * y) * (nx << 7))) + (pitchOut * x);
            q = page;
            for (i = 0; i < lines; i++) {
                memcpy(q, p, pitchOut);
                q += 0x40;
                p += pitchOut * nx;
            }
            pvrSwizzle4Page(0x80, 0x80, page, work);
            p = (dst + ((pitchIn * y) * (nx << 5))) + (pitchIn * x);
            q = work;
            for (i = 0; i < rows; i++) {
                memcpy(p, q, pitchIn);
                p += pitchIn * nx;
                q += 0x100;
            }
        }
    }
    return 0;
}

/* reorder the blocks of a texture, a 128x128 page at a time */
s32 pvrUnswizzle4(s32 width, s32 height, u8 *dst, u8 *src) {
    u8 page[0x2000];
    u8 work[0x2000];
    s32 ny;
    s32 lines;
    s32 rows;
    s32 pitchOut;
    s32 pitchIn;
    s32 nx;
    s32 x;
    s32 y;
    s32 i;
    u8 *p;
    u8 *q;
    memset(page, 0, 0x2000);
    memset(work, 0, 0x2000);
    nx = ((width - 1) / 128) + 1;
    ny = ((height - 1) / 128) + 1;
    if (nx == 1) {
        pitchOut = width / 2;
        rows = width / 4;
    } else {
        pitchOut = 0x40;
        rows = 0x20;
    }
    if (ny == 1) {
        lines = height;
        pitchIn = height << 1;
    } else {
        pitchIn = 0x100;
        lines = 0x80;
    }
    for (y = 0; y < ny; y++) {
        for (x = 0; x < nx; x++) {
            p = (src + ((pitchIn * y) * (nx << 5))) + (pitchIn * x);
            q = work;
            for (i = 0; i < rows; i++) {
                memcpy(q, p, pitchIn);
                q += 0x100;
                p += pitchIn * nx;
            }
            pvrUnswizzle4Page(0x80, 0x80, page, work);
            p = (dst + ((pitchOut * y) * (nx << 7))) + (pitchOut * x);
            q = page;
            for (i = 0; i < lines; i++) {
                memcpy(p, q, pitchOut);
                p += pitchOut * nx;
                q += 0x40;
            }
        }
    }
    return 0;
}
