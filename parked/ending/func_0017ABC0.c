// Parked: score 1735.
#include "common.h"

typedef struct  {
    s32 stride;
    s32 unk4[7];
} Target17A638;
extern u16 D_0017FACC;
extern u16 D_0017FACE;
extern u8 D_0017FAD0;
extern u16 D_0017FAD2;
extern u16 *gTextWork;
extern u16 *gTextTileMap;
extern u16 *D_00182878;
extern u8 *gFontGlyphs;
extern u8 gTextColor;
extern s32 gTextMapSelect;
extern u16 *D_00183188;

void FontDrawGlyphSecond(u16 code, s32 stride, s32 x, s32 y) {
    Target17A638 target;
    int new_var;
    u8 *glyph;
    u16 *base;
    u16 *limit;
    u16 *dst;
    u16 *shadow;
    u16 *edge;
    s32 total;
    s32 width;
    s32 column;
    s32 pixels;
    s32 bit;
    s32 new_var2;
    s32 more;
    u8 bits;
    gTextMapSelect = 0;
    if (code == 0x20) {
        width = 0xC;
        total = 0x120;
    } else {
        width = 0x18;
        total = 0x240;
    }
    D_0017FACC = 0;
    switch (gTextColor & 0xF) {
        case 0:
            D_0017FACC = 6;
            break;
        case 1:
            D_0017FACC = 0xF00A;
            break;
        case 2:
            D_0017FACC = 0xF000;
            break;
        case 3:
            D_0017FACC = 0x800A;
            break;
        case 10:
            D_0017FACC = 0xFCC0;
            break;
        case 11:
            D_0017FACC = 0xFB55;
            break;
        case 12:
            D_0017FACC = 0xF4AC;
            break;
        case 13:
            D_0017FACC = 0xF8CA;
            break;
        case 14:
            D_0017FACC = 0xF666;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 15:
            D_0017FACC = 0xFCCC;
            break;
    }
    D_0017FACE = 0;
    switch (gTextColor & 0xF0) {
        case 0x00:
            D_0017FACE = 6;
            break;
        case 0x10:
            D_0017FACE = 0xF00A;
            break;
        case 0x20:
            D_0017FACE = 0xF000;
            break;
        case 0x30:
            D_0017FACE = 0x800A;
            break;
        case 0xA0:
            D_0017FACE = 0xFCC0;
            break;
        case 0xB0:
            D_0017FACE = 0xFB55;
            break;
        case 0xC0:
            D_0017FACE = 0xF4AC;
            break;
        case 0xD0:
            D_0017FACE = 0xF8CA;
            break;
        case 0xE0:
            D_0017FACE = 0xF666;
            break;
        case 0x40:
        case 0x50:
        case 0x60:
        case 0x70:
        case 0x80:
        case 0x90:
        case 0xF0:
            D_0017FACE = 0xFCCC;
            break;
    }
    if (code >= 0x100) {
        glyph = (gFontGlyphs + (((code & 0xFF) - 0x20) * (total >> 3))) + (((total >> 3) * 0xD0) * (((code & 0xF00) >> 8) + 1));
    } else {
        glyph = gFontGlyphs + ((code - 0x20) * (total >> 3));
    }
    column = 0;
    pixels = 0;
    target.stride = stride;
    y *= stride;
    if (D_0017FAD2 & 2) {
        base = D_00182878;
        limit = D_00183188;
        dst = (base + y) + x;
    } else
        if (gTextMapSelect == 1) {
        do {
        }
        while (0);
        base = gTextTileMap;
        limit = D_00182878;
        dst = (base + y) + x;
    } else {
        base = gTextWork;
        limit = gTextTileMap;
        dst = (base + y) + x;
    }
    new_var2 = stride;
    switch (D_0017FAD0) {
        case 0:
            shadow = (dst + new_var2) + 1;
            edge = dst;
            break;
        case 1:
            shadow = dst + 2;
            edge = dst + (new_var2 * 2);
            break;
        default:
            edge = dst;
            shadow = edge;
            break;
    }
    if (total != 0) {
        do {
            bits = *(glyph++);
            for (bit = 0; bit < 8; bit++) {
                if (bits & 0x80) {
                    if ((dst >= base) && (dst < limit)) {
                        *dst = D_0017FACC;
                    }
                    new_var = -1;
                    switch (D_0017FAD0) {
                        case 1:
                            if ((edge >= gTextWork) && (edge < D_00183188)) {
                            *edge = 0xF000;
                            if (dst[-1] != D_0017FACC) {
                                dst[new_var] = 0xF000;
                            }
                            if (dst[1] != D_0017FACC) {
                                dst[1] = 0xF000;
                            }
                            if ((*(dst - new_var2)) != D_0017FACC) {
                                *(dst - new_var2) = 0xF000;
                            }
                            if (dst[stride] != D_0017FACC) {
                                dst[new_var2] = 0xF000;
                            }
                        }
                        case 0:
                            if ((shadow >= gTextWork) && (shadow < D_00183188)) {
                            *shadow = 0xF000;
                        }
                            break;
                    }
                } else
                    if ((dst >= base) && (dst < limit)) {
                    if ((code == 0x20) || ((*dst) == 0)) {
                        *dst = D_0017FACE;
                    }
                }
                bits <<= 1;
                pixels++;
                more = pixels < total;
                if (!more) {
                    break;
                }
                column++;
                dst++;
                shadow++;
                edge++;
                if (column >= width) {
                    column = 0;
                    dst = (dst - width) + new_var2;
                    shadow = (shadow - width) + stride;
                    edge = edge - width;
                    edge = edge + new_var2;
                }
            }
        }
        while (pixels < total);
    }
}
