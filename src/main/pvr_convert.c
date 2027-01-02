/* Converting Dreamcast (PVR) textures to the GS's formats. */
#include "common.h"

/* pvrConvTexture was built without knowing that the format is a byte */
#define UNPACK ((void (*)(u16, u8 *, u8 *, u8 *, u8 *, s32))pvrUnpackColor16)

#define PUT_PIXEL(p, i)               \
    ((u8 *)(p) + ((i) << 2))[0] = r; \
    ((u8 *)(p) + ((i) << 2))[1] = g; \
    ((u8 *)(p) + ((i) << 2))[2] = b; \
    ((u8 *)(p) + ((i) << 2))[3] = a

typedef struct {
    u8 unk0[0x6];
    u16 format;
    s32 group;
    s32 unkC;
    u32 width;
    u32 height;
} Texture;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color;

typedef struct {
    s32 offset[11];
} MipOffsets;

typedef struct {
    s32 offset[12];
} MipOffsetsVq;

typedef struct {
    s32 width;
    s32 height;
    u8 pad8[0x10];
    s32 stride;
} Area;

extern const MipOffsets D_003FE090;
extern const MipOffsetsVq D_003FE0C0;
extern s32 thTexTypeToPsm(s32);
extern void scePrintf(const char *, ...);

void pvrUnpackColor16(u16 c, u8 *r, u8 *g, u8 *b, u8 *a, u8 format) {
    switch (format) {
    case 0:
        *a = (c & 0x8000) >> 8;
        *r = (c & 0x7C00) >> 7;
        *g = (c & 0x3E0) >> 2;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 7;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    case 1:
        *a = 0x80;
        *r = (c & 0xF800) >> 8;
        *g = (c & 0x7E0) >> 3;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 3;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    case 2:
        *a = (c & 0xF000) >> 9;
        if (*a != 0) {
            *a += 8;
        }
        *r = (c & 0xF00) >> 4;
        *g = c & 0xF0;
        *b = c << 4;
        if (*r != 0) {
            *r += 0xF;
        }
        if (*g != 0) {
            *g += 0xF;
        }
        if (*b != 0) {
            *b += 0xF;
        }
        break;
    case 5:
        *a = 0x80;
        *r = (c & 0x7C00) >> 7;
        *g = (c & 0x3E0) >> 2;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 7;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    }
}

s32 pvrTwiddleToLinear(s32 arg0, s32 arg1) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_t0;

    var_a2 = 0;
    var_a3 = 1;
    var_t0 = 0;
    do {
        temp_v1 = (s32) (arg0 & var_a3) >> var_a2;
        var_a3 *= 4;
        var_a2 += 1;
        var_t0 += temp_v1;
    } while (var_a2 < 0xA);
    var_a2_2 = 1;
    var_a3_2 = 2;
    var_a1 = 0;
    do {
        temp_v1_2 = (s32) (arg0 & var_a3_2) >> var_a2_2;
        var_a3_2 *= 4;
        var_a2_2 += 1;
        var_a1 += temp_v1_2;
    } while (var_a2_2 < 0xA);
    return (var_t0 * arg1) + var_a1;
}

s32 pvrLog2(s32 n) {
    s32 i;
    s32 bit;

    for (i = 0, bit = 1; i < 0x10; i++, bit <<= 1) {
        if (!(bit < n)) {
            return i;
        }
    }
    return -1;
}

inline static s32 PixelTo16(u8 b, u8 g, u8 r, u8 a) {
    s32 c = ((b << 7) & 0x7C00) | ((g << 2) & 0x3E0) | (r >> 3);
    return a ? c | 0x8000 : c;
}

/* Convert a Dreamcast texture to the form the GS takes, at half its size:
 * one pixel is taken of every two by two. size holds the pixels already done
 * in its lower half and the columns wanted in its upper half. */
s32 pvrConvTexture(Texture *tex, u16 *book, u8 *data, u8 *out, u32 size) {
    s32 w;
    s32 format;
    s32 h;
    u32 cols;
    s32 psm;
    s32 count = 1;
    s32 x, y;
    s32 index;
    s32 step;
    u32 pos;
    s32 quad;
    u8 r, g, b, a;
    u8 *src = data;
    Color *p;
    u16 *q;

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
    if ((format & 0x7F00) == 0x100) {
        src = data + 6;
        if ((u8)format != 2) {
            src = data;
        }
    }
    switch (format & 0x7F00) {
        case 0x200:
        case 0x1200: {
                MipOffsets table = D_003FE090;

                src += table.offset[pvrLog2(tex->width)];
                if ((format & 0x7F00) == 0x1200) {
                    src += 4;
                }
            }
        case 0x100:
        case 0x900:
        case 0xD00:
            for (; count != 0; count--) {
                quad = 0;
                for (y = 0; y < h; y += 2) {
                    for (x = 0; x < cols; x += 2) {
                        if ((u8)format == 6) {
                            b = src[0];
                            g = src[1];
                            r = src[2];
                            a = src[3] >> 1;
                            step = 16;
                        } else {
                            UNPACK(*(u16 *)src, &r, &g, &b, &a, format);
                            step = (format & 0x7F00) == 0x900 ? 4 : 8;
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
                                                    p = (Color *)out + pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, w >> 1);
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
                                                    q = (u16 *)out + pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, w >> 1);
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
                                                    p = (Color *)out + pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, tex->width >> 1);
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
                                                    q = (u16 *)out + pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, tex->width >> 1);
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
                                            p = (Color *)out + ((y * (w >> 1) + x) >> 1);
                                            PUT_PIXEL(p, 0);
                                            break;
                                        case 2:
                                            ((u16 *)out)[(y * (w >> 1) + x) >> 1] = PixelTo16(b, g, r, a);
                                            break;
                                    }
                                    break;
                            }
                        }
                        pos += step;
                    }
                    if (cols != w) {
                        src += step * ((w - cols) >> 1);
                        pos += step * ((w - cols) >> 1);
                    }
                    step = 0;
                    if ((format & 0x7F00) == 0x900) {
                        if ((u8)format == 6) {
                            step = w * 4;
                        } else {
                            step = w * 2;
                        }
                    }
                    src += step;
                    pos += step;
                }
                if ((format & 0x7F00) == 0xD00) {
                    if (tex->width > tex->height) {
                        if ((u8)format == 6) {
                            out += (tex->height >> 1) * 4;
                        } else {
                            out += (tex->height >> 1) * 2;
                        }
                    } else if (tex->width < tex->height) {
                        if ((u8)format == 6) {
                            out += (tex->width >> 1) * (tex->width >> 1) * 4;
                        } else {
                            out += (tex->width >> 1) * (tex->width >> 1) * 2;
                        }
                    }
                }
            }
            break;
        case 0x400:
        case 0x1100: {
                MipOffsetsVq table = D_003FE0C0;

                src += table.offset[pvrLog2(tex->width)];
            }
        case 0x300:
        case 0x1000:
            for (y = 0; y < h; y += 2) {
                for (x = 0; x < cols; x += 2) {
                    if (pos >= size) {
                        UNPACK(book[*src * 4], &r, &g, &b, &a, format);
                        switch (psm) {
                            case 0:
                                p = (Color *)out + pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, w >> 1);
                                PUT_PIXEL(p, 0);
                                break;
                            case 2:
                                ((u16 *)out)[pvrTwiddleToLinear((y * (w >> 1) + x) >> 1, w >> 1)] = PixelTo16(b, g, r, a);
                                break;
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
                scePrintf(STR_003FE0F0, cols, w);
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
            for (; count != 0; count--) {
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                index = pvrTwiddleToLinear(x, w);
                            }
                            switch (y) {
                                case 0:
                                    out[index >> 1] = *src & 0xF;
                                    break;
                                case 1:
                                    out[(index + w) >> 1] = *src++ >> 4;
                                    break;
                                case 2:
                                    out[(index + 1) >> 1] |= (*src & 0xF) << 4;
                                    break;
                                case 3:
                                    out[(index + w + 1) >> 1] |= *src++ & 0xF0;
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
                scePrintf(STR_003FE120, cols, w);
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
            for (; count != 0; count--) {
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                index = pvrTwiddleToLinear(x, w);
                                out[index] = *src;
                            } else {
                                switch (y) {
                                    case 1:
                                        (out + index)[w] = *src;
                                        break;
                                    case 2:
                                        (out + index)[1] = *src;
                                        break;
                                    case 3:
                                        (out + (w + index))[1] = *src;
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
            scePrintf(STR_003FE150, format & 0x7F00);
            break;
    }
    return 1;
}

/* Convert a Dreamcast texture to the form the GS takes, at its full size
 * (pvrConvTexture halves it). size holds the pixels already done in its lower
 * half and the columns wanted in its upper half. With an area, only that
 * rectangle of a plain texture is converted. */
s32 pvrConvTextureFullSize(Texture *tex, u16 *book, u8 *data, u8 *out, u32 size, Area *area) {
    s32 format;
    s32 w;
    s32 step;
    s32 h;
    s32 psm;
    u32 cols;
    s32 x, y;
    s32 index;
    u8 *src;
    s32 quad;
    Color *p;
    u16 *q;
    u32 pos;
    s32 count = 1;
    u8 r, g, b, a;

    src = data;
    psm = thTexTypeToPsm(tex->group);
    pos = 0;
    cols = size >> 16;
    format = tex->format;
    w = tex->width;
    h = tex->height;
    size &= 0xFFFF;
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
                if ((u8)format == 6) {
                    b = src[0];
                    g = src[1];
                    r = src[2];
                    a = src[3] >> 1;
                    step = 4;
                } else {
                    step = 2;
                    UNPACK(*(u16 *)src, &r, &g, &b, &a, format);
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

                {
                    s32 next = x + 1;

                    if (area->width == next) {
                        pos += step * (w - next);
                        src += step * (area->stride - next);
                        x = w;
                    }
                }
            }
            if (area->height == y + 1) {
                break;
            }
        }
        return 1;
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
        case 0x100:
        case 0x900:
        case 0xD00:
            for (; count != 0; count--) {
                quad = 0;
                for (y = 0; y < h; y++) {
                    for (x = 0; x < cols; x++) {
                        if ((u8)format == 6) {
                            b = src[0];
                            g = src[1];
                            r = src[2];
                            a = src[3] >> 1;
                            step = 4;
                        } else {
                            step = 2;
                            UNPACK(*(u16 *)src, &r, &g, &b, &a, format);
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
                        if ((u8)format == 6) {
                            out += tex->height * 4;
                        } else {
                            out += tex->height * 2;
                        }
                    } else if (tex->width < tex->height) {
                        if ((u8)format == 6) {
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
            quad = 0;
            for (y = 0; y < h; y += 4) {
                for (x = 0; x < cols * 4; x += 4) {
                    if ((u8)format == 6) {
                        step = 4;
                    } else {
                        step = 2;
                    }
                    for (index = 0; index < 4; index++) {
                        if (pos >= size) {
                            UNPACK(book[*src * 4 + index], &r, &g, &b, &a, format);
                            switch (psm) {
                            case 0:
                                switch (index) {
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
                                switch (index) {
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
                    if ((u8)format == 6) {
                        step = 1;
                    } else {
                        step = 1;
                    }
                    src += step * ((w - cols) >> 1);
                    pos += step * ((w - cols) >> 1);
                }
            }
            break;
        case 0x500:
            if (cols != w) {
                scePrintf(STR_003FE0F0, cols, w);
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
            for (; count != 0; count--) {
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                index = pvrTwiddleToLinear(x, w);
                            }
                            switch (y) {
                            case 0:
                                out[index >> 1] = *src & 0xF;
                                break;
                            case 1:
                                out[(index + w) >> 1] = *src++ >> 4;
                                break;
                            case 2:
                                out[(index + 1) >> 1] |= (*src & 0xF) << 4;
                                break;
                            case 3:
                                out[(index + w + 1) >> 1] |= *src++ & 0xF0;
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
                scePrintf(STR_003FE120, cols, w);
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
            for (; count != 0; count--) {
                for (x = 0; x < w * h; x += 4) {
                    for (y = 0; y < 4; y++) {
                        if (pos >= size) {
                            if (y == 0) {
                                index = pvrTwiddleToLinear(x, w);
                                out[index] = *src;
                            } else {
                                switch (y) {
                                case 1:
                                    (out + index)[w] = *src;
                                    break;
                                case 2:
                                    (out + index)[1] = *src;
                                    break;
                                case 3:
                                    (out + (w + index))[1] = *src;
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
