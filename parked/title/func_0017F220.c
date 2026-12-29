// Parked: score 3085. Register allocation differs throughout. FontDrawGlyphSecond is the same code.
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

void FontDrawGlyph(u16 code, s32 stride, s32 x, s32 y) {
    volatile s32 keep[8];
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
    u8 bits;
    s32 temp_new;
    gTextMapSelect = 0;
    if (code == 0x20) {
        do {
            cols = 0xC;
        }
        while (0);
        size = 0x120;
    } else {
        do {
            cols = 0x18;
        }
        while (0);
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
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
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
        case 0x50:
        case 0x60:
        case 0x70:
        case 0x80:
        case 0x90:
        case 0xF0:
            D_00187B72 = 0xFCCC;
            break;
    }
    if (code >= 0x100) {
        u16 wide = 0xD0;
        s32 bytes = size >> 3;
        glyph = (gFontGlyphs + (((code & 0xFF) - 0x20) * bytes)) + ((((code & 0xF00) >> 8) + 1) * (bytes * wide));
    } else {
        glyph = gFontGlyphs + ((code - 0x20) * (size >> 3));
    }
    n = 0;
    col = 0;
    do {
    }
    while (0);
    keep[0] = stride;
    temp_new = y * stride;
    if (D_00187B76 & 2) {
        base = D_0018BA94;
        dst = (base + temp_new) + x;
        limit = D_0018EFA4;
    } else
        if (gTextMapSelect == 1) {
        base = gTextTileMap;
        dst = (base + temp_new) + x;
        limit = D_0018BA94;
    } else {
        base = titleTextWork;
        dst = (base + temp_new) + x;
        limit = gTextTileMap;
    }
    switch (D_00187B74) {
        case 0:
            under = dst;
            shade = (dst + stride) + 1;
            break;
        case 1:
            shade = dst + 2;
            under = dst + (stride * 2);
            break;
        default:
            under = dst;
            shade = under;
            break;
    }
    if (size != 0) {
        do {
            bits = *(glyph++);
            for (i = 0; i < 8; i++) {
                if (bits & 0x80) {
                    if ((dst >= base) && (dst < limit)) {
                        *dst = D_00187B70;
                    }
                    switch (D_00187B74) {
                        case 1:
                            if ((under >= titleTextWork) && (under < D_0018EFA4)) {
                            *under = 0xF000;
                            if (dst[-1] != D_00187B70) {
                                dst[-1] = 0xF000;
                            }
                            if (dst[1] != D_00187B70) {
                                dst[1] = 0xF000;
                            }
                            if (dst[-stride] != D_00187B70) {
                                dst[-stride] = 0xF000;
                            }
                            if (dst[stride] != D_00187B70) {
                                do {
                                    dst[stride] = 0xF000;
                                }
                                while (0);
                            }
                        }
                        case 0:
                            if ((shade >= titleTextWork) && (shade < D_0018EFA4)) {
                            *shade = 0xF000;
                        }
                            break;
                    }
                } else
                    if (((dst >= base) && (dst < limit)) && ((code == 0x20) || ((*dst) == 0))) {
                    *dst = D_00187B72;
                }
                bits = (bits << 1) & 0xFE;
                if ((++n) >= size) {
                    break;
                }
                col++;
                dst++;
                shade++;
                do {
                    under++;
                }
                while (0);
                if (col >= cols) {
                    col = 0;
                    shade = ((u16 *) (((u8 *) shade) - cols)) + stride;
                    under = ((u16 *) (((u8 *) under) - cols)) + stride;
                    dst = ((u16 *) (((u8 *) dst) - cols)) + stride;
                }
            }
        }
        while (n < size);
    }
}
