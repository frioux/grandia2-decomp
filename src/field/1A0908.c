#include "common.h"

/* Draws one glyph of the font, a bit per dot, into the text bitmaps: the dots
 * in the text colour with its shadow or outline, the rest in the back colour. */

extern u8 gMsgTextColor;
extern u8 *gFontGlyphData;
extern u16 *gTextWork;
extern u16 *gTextSideBitmap;
extern u16 *gTextLineBitmap;
extern u16 D_0023728C;
extern u16 D_0023728E;
extern u8 gTextEdgeStyle;
extern u16 gTextFlags;
extern s32 gTextMapUseSide;
extern u16 *gTextLineBitmapEnd;

void FontDrawGlyph(u16 c, s32 pitch, s32 x, s32 y) {
    s32 total;
    s32 width;
    u8 *src;
    u16 *base;
    u16 *end;
    u16 *p;
    u16 *under;
    u16 *drop;
    s32 column;
    s32 i;
    s32 j;
    u8 bits;
    s32 work[8];
    s32 more;

    if (x >= 504.0f) {
        gTextMapUseSide = 1;
        x = 0;
        y = (gTextFlags & 0x8000) ? 0x68 : y;
        pitch = 0x20;
    } else {
        gTextMapUseSide = 0;
    }
    if (c == 0x20) {
        width = 0xC;
        total = 0x120;
    } else {
        width = 0x18;
        total = 0x240;
    }
    D_0023728C = 0;
    switch (gMsgTextColor & 0xF) {
    case 0:
        D_0023728C = 6;
        break;
    case 1:
        D_0023728C = 0xF00A;
        break;
    case 2:
        D_0023728C = 0xF000;
        break;
    case 3:
        D_0023728C = 0x800A;
        break;
    case 4:
        D_0023728C = 0xFCCC;
        break;
    case 5:
        D_0023728C = 0xFCCC;
        break;
    case 6:
        D_0023728C = 0xFCCC;
        break;
    case 7:
        D_0023728C = 0xFCCC;
        break;
    case 8:
        D_0023728C = 0xFCCC;
        break;
    case 9:
        D_0023728C = 0xFCCC;
        break;
    case 10:
        D_0023728C = 0xFCC0;
        break;
    case 11:
        D_0023728C = 0xFB55;
        break;
    case 12:
        D_0023728C = 0xF4AC;
        break;
    case 13:
        D_0023728C = 0xF8CA;
        break;
    case 14:
        D_0023728C = 0xF666;
        break;
    case 15:
        D_0023728C = 0xFCCC;
        break;
    }
    D_0023728E = 0;
    switch (gMsgTextColor & 0xF0) {
    case 0x00:
        D_0023728E = 6;
        break;
    case 0x10:
        D_0023728E = 0xF00A;
        break;
    case 0x20:
        D_0023728E = 0xF000;
        break;
    case 0x30:
        D_0023728E = 0x800A;
        break;
    case 0x40:
        D_0023728E = 0xFCCC;
        break;
    case 0x50:
        D_0023728E = 0xFCCC;
        break;
    case 0x60:
        D_0023728E = 0xFCCC;
        break;
    case 0x70:
        D_0023728E = 0xFCCC;
        break;
    case 0x80:
        D_0023728E = 0xFCCC;
        break;
    case 0x90:
        D_0023728E = 0xFCCC;
        break;
    case 0xA0:
        D_0023728E = 0xFCC0;
        break;
    case 0xB0:
        D_0023728E = 0xFB55;
        break;
    case 0xC0:
        D_0023728E = 0xF4AC;
        break;
    case 0xD0:
        D_0023728E = 0xF8CA;
        break;
    case 0xE0:
        D_0023728E = 0xF666;
        break;
    case 0xF0:
        D_0023728E = 0xFCCC;
        break;
    }
    if (c >= 0x100) {
        s32 size = total >> 3;
        s32 page = size * 0xD0;

        src = gFontGlyphData + ((c & 0xFF) - 0x20) * size;
        src += (((c & 0xF00) >> 8) + 1) * page;
    } else {
        src = gFontGlyphData + ((c - 0x20) * (total >> 3));
    }
    work[0] = pitch;
    column = 0;
    i = 0;
    y *= pitch;
    if (gTextFlags & 2) {
        p = gTextLineBitmap + y + x;
        base = gTextLineBitmap;
        end = gTextLineBitmapEnd;
    } else if (gTextMapUseSide == 1) {
        p = gTextSideBitmap + y + x;
        base = gTextSideBitmap;
        end = gTextLineBitmap;
    } else {
        p = gTextWork + y + x;
        base = gTextWork;
        end = gTextSideBitmap;
    }
    switch (gTextEdgeStyle) {
    case 0:
        drop = p + pitch + 1;
        under = p;
        break;
    case 1:
        drop = p + 2;
        under = p + (pitch * 2);
        break;
    default:
        drop = under = p;
        break;
    }
    if (total != 0) {
        do {
            bits = *src++;
            for (j = 0; j < 8; j++) {
                if (bits & 0x80) {
                    if ((p >= base) && (p < end)) {
                        *p = D_0023728C;
                    }
                    switch (gTextEdgeStyle) {
                    case 1:
                        if ((under >= gTextWork) && (under < gTextLineBitmapEnd)) {
                            *under = 0xF000;
                            if (*(p - 1) != D_0023728C) {
                                *(p - 1) = 0xF000;
                            }
                            if (*(p + 1) != D_0023728C) {
                                *(p + 1) = 0xF000;
                            }
                            if (*(p - pitch) != D_0023728C) {
                                *(p - pitch) = 0xF000;
                            }
                            if (*(p + pitch) != D_0023728C) {
                                *(p + pitch) = 0xF000;
                            }
                        }
                    case 0:
                        if ((drop >= gTextWork) && (drop < gTextLineBitmapEnd)) {
                            *drop = 0xF000;
                        }
                        break;
                    }
                } else if ((p >= base) && (p < end)) {
                    if (c == 0x20) {
                        *p = D_0023728E;
                    } else if (*p == 0) {
                        *p = D_0023728E;
                    }
                }
                more = ++i < total;
                bits <<= 1;
                if (!more) {
                    break;
                }
                column++;
                p++;
                drop++;
                under++;
                if (column >= width) {
                    p -= width;
                    drop -= width;
                    under -= width;
                    column = 0;
                    p += pitch;
                    drop += pitch;
                    under += pitch;
                }
            }
        } while (i < total);
    }
}
