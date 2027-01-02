/* score 187: code and frame size (496) match; only spill-slot numbers differ.
 *
 * `blue` is a probe, not source: it is read in the VQ case without having been
 * set there. It costs one more spill slot, which gives the disc's frame (without
 * it: 537, frame 480), but it is loaded from the stack where the disc takes
 * sp+2. A valid form, `u8 *red = &r;` in the block loop and passed to its call,
 * scores 298.
 *
 * The disc has two unused 4-byte spill slots between that of the y*w index
 * temporaries and that of gcse's x+1, and the (u8)format temporary in the last
 * slot. The order of gcse's temporaries follows its hash table (size from the
 * insn count, hash from register numbers): dead `h = N;` statements and unused
 * locals reorder them without changing code (best 528 without `blue`, 179 with).
 * Ruled out, none of them adding a slot: declaration counts alone, operand and
 * statement rewrites, temporaries for repeated expressions, inline helpers for
 * the unpack call, PixelTo16 through pointers, PUT_PIXEL and the 32-bit read,
 * unused pointers to r, g, b, a, and about 20 minutes of the permuter. */
#include "common.h"

typedef struct {
    u8 pad0[6];
    u16 format;
    s32 group;
    s32 unkC;
    u32 width;
    u32 height;
} Texture;
typedef struct {
    s32 width;
    s32 height;
    u8 pad8[0x10];
    s32 stride;
} Area;
typedef struct {
    u8 r, g, b, a;
} Color;
typedef struct {
    s32 offset[11];
} MipOffsets;
typedef struct {
    s32 offset[12];
} MipOffsetsVq;
extern const MipOffsets D_003FE090;
extern const MipOffsetsVq D_003FE0C0;
extern void pvrUnpackColor16(u16, u8 *, u8 *, u8 *, u8 *, s32);
extern s32 pvrTwiddleToLinear(s32, s32);
extern s32 pvrLog2(s32);
extern s32 thTexTypeToPsm(s32);
extern void scePrintf(const char *, ...);
extern const char D_003FE0F0[], D_003FE120[];

#define PUT_PIXEL(p, i)               \
    ((u8 *)(p) + ((i) << 2))[0] = r; \
    ((u8 *)(p) + ((i) << 2))[1] = g; \
    ((u8 *)(p) + ((i) << 2))[2] = b; \
    ((u8 *)(p) + ((i) << 2))[3] = a

inline static s32 PixelTo16(u8 b, u8 g, u8 r, u8 a) {
    s32 c = ((b << 7) & 0x7C00) | ((g << 2) & 0x3E0) | (r >> 3);
    return a ? c | 0x8000 : c;
}



#define INDEX index

#define K index

#define LOOP for (; count != 0; count--) {

#define RET return 1;

#define F1 (u8)format
#define F2 (u8)format
#define F3 (u8)format
#define F4 (u8)format

#define C4 cols * 4
/* Convert a Dreamcast texture to the form the GS takes, at half its size:
 * one pixel is taken of every two by two. size holds the pixels already done
 * in its lower half and the columns wanted in its upper half. */
s32 pvrConvTextureFullSize(Texture *tex, u16 *book, u8 *data, u8 *out, u32 size, Area *area) {
    s32 w;
    s32 format;
    s32 h;
    u32 cols;
    s32 psm;
    s32 count = 1;
    s32 x;
    s32 y;
    s32 index;
    u8 *src = data;
    s32 step;
    u32 pos;
    s32 quad;
    s32 k;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Color *p;
    u16 *q;
    u8 *blue;

    psm = thTexTypeToPsm(tex->group);
    pos = 0;
    cols = size >> 16;
    size &= 0xFFFF;
    format = tex->format;
    w = tex->width;
    h = tex->height;
    if (cols == 0) {
        cols = w;
    }
    if ((format & 0x7F00) == 0xD00) {
        if (h < w) {
            count = w / h;
            w = h;
        } else if (w < h) {
            count = h / w;
            h = w;
        }
    }
    if (area != 0) {
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                if (F1 == 6) {
                            b = src[0];
                            g = src[1];
                            r = src[2];
                            a = src[3] >> 1;
                            step = 4;
                        } else {
                            step = 2;
pvrUnpackColor16(*(u16 *)src, &r, &g, &b, &a, format);
                        }
                        src += step;

                if (pos >= size) {
                    switch (psm) {
                    case 0:
                        p = (Color *)out + (y * w + x);
                        PUT_PIXEL(p, 0);
                        break;
                    case 2:
                        ((u16 *)out)[y * w + x] = PixelTo16(b, g, r, a);
                        break;
                    }
                }
                pos += step;

{ s32 next = x + 1;
                if (area->width == next) {
                    pos += step * (w - next);
                    src += step * (area->stride - next);

                    x = w;
                }}
            }
            if (area->height == y + 1) {
                break;
            }
        }
RET
    } else {
    switch (format & 0x7F00) {
        case 0x200:
        case 0x1200: {
                MipOffsets table = D_003FE090;

                src = data + table.offset[pvrLog2(tex->width)];
                if ((format & 0x7F00) == 0x1200) {
                    src += 4;
                }
            }
        blue = &b;
        case 0x100:
        case 0x900:
        case 0xD00:
            LOOP
                quad = 0;
                for (y = 0; y < h; y++) {
                    for (x = 0; x < cols; x++) {
                        if (F2 == 6) {
                            b = src[0];
                            g = src[1];
                            r = src[2];
                            a = src[3] >> 1;
                            step = 4;
                        } else {
                            step = 2;
pvrUnpackColor16(*(u16 *)src, &r, &g, &b, &a, format);
                        }
                        src += step;
                        if (pos >= size) {
                            switch (format & 0x7F00) {
                                case 0x100:
                                case 0x200:
                                case 0x1200:
                                    switch (psm) {
                                        case 0:
                                            switch (quad) {
                                                case 0:
                                                    p = (Color *)out + pvrTwiddleToLinear(y * w + x, w);
                                                    PUT_PIXEL(p, 0);
                                                    break;
                                                case 1:
                                                    PUT_PIXEL(p, w);
                                                    break;
                                                case 2:
                                                    PUT_PIXEL(p, 1);
                                                    break;
                                                case 3:
                                                    PUT_PIXEL(p, w + 1);
                                                    break;
                                            }
                                            break;
                                        case 2:
                                            switch (quad) {
                                                case 0:
                                                    q = (u16 *)out + pvrTwiddleToLinear(y * w + x, w);
                                                    *q = PixelTo16(b, g, r, a);
                                                    break;
                                                case 1:
                                                    q[w] = PixelTo16(b, g, r, a);
                                                    break;
                                                case 2:
                                                    q[1] = PixelTo16(b, g, r, a);
                                                    break;
                                                case 3:
                                                    q[w + 1] = PixelTo16(b, g, r, a);
                                                    break;
                                            }
                                            break;
                                    }
                                    break;
                                case 0xD00:
                                    switch (psm) {
                                        case 0:
                                            switch (quad) {
                                                case 0:
                                                    p = (Color *)out + pvrTwiddleToLinear(y * w + x, tex->width);
                                                    PUT_PIXEL(p, 0);
                                                    break;
                                                case 1:
                                                    PUT_PIXEL(p, tex->width);
                                                    break;
                                                case 2:
                                                    PUT_PIXEL(p, 1);
                                                    break;
                                                case 3:
                                                    PUT_PIXEL(p, tex->width + 1);
                                                    break;
                                            }
                                            break;
                                        case 2:
                                            switch (quad) {
                                                case 0:
                                                    q = (u16 *)out + pvrTwiddleToLinear(y * w + x, tex->width);
                                                    *q = PixelTo16(b, g, r, a);
                                                    break;
                                                case 1:
                                                    q[tex->width] = PixelTo16(b, g, r, a);
                                                    break;
                                                case 2:
                                                    q[1] = PixelTo16(b, g, r, a);
                                                    break;
                                                case 3:
                                                    q[tex->width + 1] = PixelTo16(b, g, r, a);
                                                    break;
                                            }
                                            break;
                                    }
                                    break;
                                case 0x900:
                                    switch (psm) {
                                        case 0:
                                            p = (Color *)out + (y * w + x);
                                            PUT_PIXEL(p, 0);
                                            break;
                                        case 2:
                                            ((u16 *)out)[y * w + x] = PixelTo16(b, g, r, a);
                                            break;
                                    }
                                    break;
                            }
                        }
                        quad++;
                        pos += step;
                        quad &= 3;
                    }
                    if (cols != w) {
                        src += step * (w - cols);
                        pos += step * (w - cols);
                    }
}
if ((format & 0x7F00) == 0xD00) {
                    if (tex->width > tex->height) {
                        if (F3 == 6) {
                            out += tex->height * 4;
                        } else {
                            out += tex->height * 2;
                        }
                    } else if (tex->width < tex->height) {
                        if (F4 == 6) {
                            out += tex->width * tex->width * 4;
                        } else {
                            out += tex->width * tex->width * 2;
                        }
                    }
                }
            }
            break;
        case 0x400:
        case 0x1100: {
                MipOffsetsVq table = D_003FE0C0;

                src = data + table.offset[pvrLog2(tex->width)];
            }
        case 0x300:
        case 0x1000:
            for (y = 0; y < h; y += 4) {
                for (x = 0; x < C4; x += 4) {
                    for (K = 0; K < 4; K++) {
                        if (pos >= size) {
                            pvrUnpackColor16(book[*src * 4 + K], &r, &g, blue, &a, format);
                            switch (psm) {
                            case 0:
                                switch (K) {
                                case 0:
                                    p = (Color *)out + pvrTwiddleToLinear(y * w + x, w);
                                    PUT_PIXEL(p, 0);
                                    break;
                                case 1:
                                    PUT_PIXEL(p, w);
                                    break;
                                case 2:
                                    PUT_PIXEL(p, 1);
                                    break;
                                case 3:
                                    PUT_PIXEL(p, w + 1);
                                    break;
                                }
                                break;
                            case 2:
                                switch (K) {
                                case 0:
                                    q = (u16 *)out + pvrTwiddleToLinear(y * w + x, w);
                                    *q = PixelTo16(b, g, r, a);
                                    break;
                                case 1:
                                    q[w] = PixelTo16(b, g, r, a);
                                    break;
                                case 2:
                                    q[1] = PixelTo16(b, g, r, a);
                                    break;
                                case 3:
                                    q[w + 1] = PixelTo16(b, g, r, a);
                                    break;
                                }
                                break;
                            }
                        }
                    }
                    src++;
                    pos++;
                }
                if (cols != w) {
                    src += (w - cols) >> 1;
                    pos += (w - cols) >> 1;
                }
            }
            break;
        case 0x500:
            if (cols != w) {
                scePrintf(D_003FE0F0, cols, w);
                for (;;) {
                }
            }
            if (tex->width != tex->height) {
                if (h < w) {
                    count = w / h;
                    w = h;
                } else if (w < h) {
                    count = h / w;
                    h = w;
                }
            }
            LOOP
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                INDEX = pvrTwiddleToLinear(x, w);
                            }
                            switch (y) {
                                case 0:
                                    out[INDEX >> 1] = *src & 0xF;
                                    break;
                                case 1:
                                    out[(INDEX + w) >> 1] = *src++ >> 4;
                                    break;
                                case 2:
                                    out[(INDEX + 1) >> 1] |= (*src & 0xF) << 4;
                                    break;
                                case 3:
                                    out[(INDEX + w + 1) >> 1] |= *src++ & 0xF0;
                                    break;
                            }
                        } else if (y & 1) {
                            src++;
                            pos++;
                        }
                    }
                }
                if (tex->width != tex->height) {
                    if (tex->height < tex->width) {
                        out += tex->height >> 1;
                    } else if (tex->width < tex->height) {
                        out += (tex->width * tex->width) >> 1;
                    }
                }
            }
            break;
        case 0x700:
            if (cols != w) {
                scePrintf(D_003FE120, cols, w);
                for (;;) {
                }
            }
            if (tex->width != tex->height) {
                if (h < w) {
                    count = w / h;
                    w = h;
                } else if (w < h) {
                    count = h / w;
                    h = w;
                }
            }
            LOOP
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                INDEX = pvrTwiddleToLinear(x, w);
                                out[INDEX] = *src;
                            } else {
                                switch (y) {
                                    case 1:
                                        (out + INDEX)[w] = *src;
                                        break;
                                    case 2:
                                        (out + INDEX)[1] = *src;
                                        break;
                                    case 3:
                                        (out + (w + INDEX))[1] = *src;
                                        break;
                                }
                            }
                        }
                        src++;
                        pos++;
                    }
                }
                if (tex->width != tex->height) {
                    if (tex->height < tex->width) {
                        out += tex->height;
                    } else if (tex->width < tex->height) {
                        out += tex->width * tex->width;
                    }
                }
            }
            break;
        default:
            scePrintf(STR_003FE170, format & 0x7F00);
            break;
    }
    }
    return 1;
}
