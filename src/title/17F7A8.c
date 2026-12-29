#include "common.h"

extern u16 D_00187B70;
extern u16 D_00187B72;
extern u8 D_00187B74;
extern u16 D_00187B76;
extern u16 *titleTextWork;
extern u16 *gTextTileMap;
extern u16 *D_0018BA94;
extern u8 *gFontGlyphs;
extern u8 gTextColor;
extern s32 gTextMapSelect;
extern u16 *D_0018EFA4;

typedef struct {
    s32 stride;
    s32 unk4[7];
} GlyphTarget;

/* draws a character of the one-bit font into the 4444 page, with its shadow or outline */
void FontDrawGlyphSecond(u16 code, s32 stride, s32 x, s32 y) {
    GlyphTarget target; /* nothing reads it */
    s32 size;
    s32 cols;
    u8 *glyph;
    u16 *base;
    u16 *limit;
    u16 *dst;
    u16 *under;
    u16 *shade;
    s32 col;
    s32 n;
    s32 i;
    s32 more;
    u8 bits;

    gTextMapSelect = 0;
    if (code == 0x20) {
        cols = 0xC;
        size = 0x120;
    } else {
        cols = 0x18;
        size = 0x240;
    }
    D_00187B70 = 0;
    switch (gTextColor & 0xF) {
    case 0:
        D_00187B70 = 6;
        break;
    case 1:
        D_00187B70 = 0xF00A;
        break;
    case 2:
        D_00187B70 = 0xF000;
        break;
    case 3:
        D_00187B70 = 0x800A;
        break;
    case 10:
        D_00187B70 = 0xFCC0;
        break;
    case 11:
        D_00187B70 = 0xFB55;
        break;
    case 12:
        D_00187B70 = 0xF4AC;
        break;
    case 13:
        D_00187B70 = 0xF8CA;
        break;
    case 14:
        D_00187B70 = 0xF666;
        break;
    case 4:
        D_00187B70 = 0xFCCC;
        break;
    case 5:
        D_00187B70 = 0xFCCC;
        break;
    case 6:
        D_00187B70 = 0xFCCC;
        break;
    case 7:
        D_00187B70 = 0xFCCC;
        break;
    case 8:
        D_00187B70 = 0xFCCC;
        break;
    case 9:
        D_00187B70 = 0xFCCC;
        break;
    case 15:
        D_00187B70 = 0xFCCC;
        break;
    }
    D_00187B72 = 0;
    switch (gTextColor & 0xF0) {
    case 0:
        D_00187B72 = 6;
        break;
    case 0x10:
        D_00187B72 = 0xF00A;
        break;
    case 0x20:
        D_00187B72 = 0xF000;
        break;
    case 0x30:
        D_00187B72 = 0x800A;
        break;
    case 0xA0:
        D_00187B72 = 0xFCC0;
        break;
    case 0xB0:
        D_00187B72 = 0xFB55;
        break;
    case 0xC0:
        D_00187B72 = 0xF4AC;
        break;
    case 0xD0:
        D_00187B72 = 0xF8CA;
        break;
    case 0xE0:
        D_00187B72 = 0xF666;
        break;
    case 0x40:
        D_00187B72 = 0xFCCC;
        break;
    case 0x50:
        D_00187B72 = 0xFCCC;
        break;
    case 0x60:
        D_00187B72 = 0xFCCC;
        break;
    case 0x70:
        D_00187B72 = 0xFCCC;
        break;
    case 0x80:
        D_00187B72 = 0xFCCC;
        break;
    case 0x90:
        D_00187B72 = 0xFCCC;
        break;
    case 0xF0:
        D_00187B72 = 0xFCCC;
        break;
    }
    if (code >= 0x100) {
        u16 wide = 0xD0;
        glyph = gFontGlyphs + ((code & 0xFF) - 0x20) * (size >> 3);
        glyph += (((code & 0xF00) >> 8) + 1) * ((size >> 3) * wide);
    } else {
        glyph = gFontGlyphs + (code - 0x20) * (size >> 3);
    }
    col = 0;
    n = 0;
    target.stride = stride;
    y *= stride;

    if (D_00187B76 & 2) {
        dst = D_0018BA94 + y + x;
        base = D_0018BA94;
        limit = D_0018EFA4;
    } else if (gTextMapSelect == 1) {
        dst = gTextTileMap + y + x;
        base = gTextTileMap;
        limit = D_0018BA94;
    } else {
        dst = titleTextWork + y + x;
        base = titleTextWork;
        limit = gTextTileMap;
    }
    switch (D_00187B74) {
    case 0:
        shade = dst + stride + 1;
        under = dst;
        break;
    case 1:
        shade = dst + 2;
        under = dst + stride * 2;
        break;
    default:
        under = dst;
        shade = under;
        break;
    }
    while (n < size) {
        bits = *glyph++;
        for (i = 0; i < 8; i++) {
            if (bits & 0x80) {
                if (dst >= base && dst < limit) {
                    *dst = D_00187B70;
                }
                switch (D_00187B74) {
                case 1:
                    if (under >= titleTextWork && under < D_0018EFA4) {
                        *under = 0xF000;
                        if (*(dst - 1) != D_00187B70) {
                            *(dst - 1) = 0xF000;
                        }
                        if (*(dst + 1) != D_00187B70) {
                            *(dst + 1) = 0xF000;
                        }
                        if (*(dst - stride) != D_00187B70) {
                            *(dst - stride) = 0xF000;
                        }
                        if (*(dst + stride) != D_00187B70) {
                            *(dst + stride) = 0xF000;
                        }
                    }
                    /* fall through */
                case 0:
                    if (shade >= titleTextWork && shade < D_0018EFA4) {
                        *shade = 0xF000;
                    }
                    break;
                }
            } else {
                if (dst >= base && dst < limit) {
                    if (code == 0x20) {
                        *dst = D_00187B72;
                    } else if (*dst == 0) {
                        *dst = D_00187B72;
                    }
                }
            }
            bits <<= 1;
            n++;
            more = n < size;
            if (more == 0) {
                break;
            }
            col++;
            dst++;
            shade++;
            under++;
            if (col >= cols) {
                dst -= cols;
                shade -= cols;
                under -= cols;
                col = 0;
                dst += stride;
                shade += stride;
                under += stride;
            }
        }
    }
}
