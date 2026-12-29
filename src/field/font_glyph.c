/*
 * Drawing a glyph of the font into a texture.
 */
#include "common.h"

/* Draws one glyph of the font, a bit per dot, into the text bitmaps: the dots
 * in the text colour with its shadow or outline, the rest in the back colour. */
extern u8 gMsgTextColor;
extern u8 *gFontGlyphData;
extern u16 *gTextWork;
extern u16 *gTextSideBitmap;
extern u16 *gTextLineBitmap;
extern u16 gFontDrawColor;
extern u16 gTextDrawColor;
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
    gFontDrawColor = 0;
    switch (gMsgTextColor & 0xF) {
    case 0:
        gFontDrawColor = 6;
        break;
    case 1:
        gFontDrawColor = 0xF00A;
        break;
    case 2:
        gFontDrawColor = 0xF000;
        break;
    case 3:
        gFontDrawColor = 0x800A;
        break;
    case 4:
        gFontDrawColor = 0xFCCC;
        break;
    case 5:
        gFontDrawColor = 0xFCCC;
        break;
    case 6:
        gFontDrawColor = 0xFCCC;
        break;
    case 7:
        gFontDrawColor = 0xFCCC;
        break;
    case 8:
        gFontDrawColor = 0xFCCC;
        break;
    case 9:
        gFontDrawColor = 0xFCCC;
        break;
    case 10:
        gFontDrawColor = 0xFCC0;
        break;
    case 11:
        gFontDrawColor = 0xFB55;
        break;
    case 12:
        gFontDrawColor = 0xF4AC;
        break;
    case 13:
        gFontDrawColor = 0xF8CA;
        break;
    case 14:
        gFontDrawColor = 0xF666;
        break;
    case 15:
        gFontDrawColor = 0xFCCC;
        break;
    }
    gTextDrawColor = 0;
    switch (gMsgTextColor & 0xF0) {
    case 0x00:
        gTextDrawColor = 6;
        break;
    case 0x10:
        gTextDrawColor = 0xF00A;
        break;
    case 0x20:
        gTextDrawColor = 0xF000;
        break;
    case 0x30:
        gTextDrawColor = 0x800A;
        break;
    case 0x40:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x50:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x60:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x70:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x80:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x90:
        gTextDrawColor = 0xFCCC;
        break;
    case 0xA0:
        gTextDrawColor = 0xFCC0;
        break;
    case 0xB0:
        gTextDrawColor = 0xFB55;
        break;
    case 0xC0:
        gTextDrawColor = 0xF4AC;
        break;
    case 0xD0:
        gTextDrawColor = 0xF8CA;
        break;
    case 0xE0:
        gTextDrawColor = 0xF666;
        break;
    case 0xF0:
        gTextDrawColor = 0xFCCC;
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
                        *p = gFontDrawColor;
                    }
                    switch (gTextEdgeStyle) {
                    case 1:
                        if ((under >= gTextWork) && (under < gTextLineBitmapEnd)) {
                            *under = 0xF000;
                            if (*(p - 1) != gFontDrawColor) {
                                *(p - 1) = 0xF000;
                            }
                            if (*(p + 1) != gFontDrawColor) {
                                *(p + 1) = 0xF000;
                            }
                            if (*(p - pitch) != gFontDrawColor) {
                                *(p - pitch) = 0xF000;
                            }
                            if (*(p + pitch) != gFontDrawColor) {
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
                        *p = gTextDrawColor;
                    } else if (*p == 0) {
                        *p = gTextDrawColor;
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

void TextBlitGlyph(u16 c, s32 pitch, s32 x, s32 y) {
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
    gFontDrawColor = 0;
    switch (gMsgTextColor & 0xF) {
    case 0:
        gFontDrawColor = 6;
        break;
    case 1:
        gFontDrawColor = 0xF00A;
        break;
    case 2:
        gFontDrawColor = 0xF000;
        break;
    case 3:
        gFontDrawColor = 0x800A;
        break;
    case 4:
        gFontDrawColor = 0xFCCC;
        break;
    case 5:
        gFontDrawColor = 0xFCCC;
        break;
    case 6:
        gFontDrawColor = 0xFCCC;
        break;
    case 7:
        gFontDrawColor = 0xFCCC;
        break;
    case 8:
        gFontDrawColor = 0xFCCC;
        break;
    case 9:
        gFontDrawColor = 0xFCCC;
        break;
    case 10:
        gFontDrawColor = 0xFCC0;
        break;
    case 11:
        gFontDrawColor = 0xFB55;
        break;
    case 12:
        gFontDrawColor = 0xF4AC;
        break;
    case 13:
        gFontDrawColor = 0xF8CA;
        break;
    case 14:
        gFontDrawColor = 0xF666;
        break;
    case 15:
        gFontDrawColor = 0xFCCC;
        break;
    }
    gTextDrawColor = 0;
    switch (gMsgTextColor & 0xF0) {
    case 0x00:
        gTextDrawColor = 6;
        break;
    case 0x10:
        gTextDrawColor = 0xF00A;
        break;
    case 0x20:
        gTextDrawColor = 0xF000;
        break;
    case 0x30:
        gTextDrawColor = 0x800A;
        break;
    case 0x40:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x50:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x60:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x70:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x80:
        gTextDrawColor = 0xFCCC;
        break;
    case 0x90:
        gTextDrawColor = 0xFCCC;
        break;
    case 0xA0:
        gTextDrawColor = 0xFCC0;
        break;
    case 0xB0:
        gTextDrawColor = 0xFB55;
        break;
    case 0xC0:
        gTextDrawColor = 0xF4AC;
        break;
    case 0xD0:
        gTextDrawColor = 0xF8CA;
        break;
    case 0xE0:
        gTextDrawColor = 0xF666;
        break;
    case 0xF0:
        gTextDrawColor = 0xFCCC;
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
                        *p = gFontDrawColor;
                    }
                    switch (gTextEdgeStyle) {
                    case 1:
                        if ((under >= gTextWork) && (under < gTextLineBitmapEnd)) {
                            *under = 0xF000;
                            if (*(p - 1) != gFontDrawColor) {
                                *(p - 1) = 0xF000;
                            }
                            if (*(p + 1) != gFontDrawColor) {
                                *(p + 1) = 0xF000;
                            }
                            if (*(p - pitch) != gFontDrawColor) {
                                *(p - pitch) = 0xF000;
                            }
                            if (*(p + pitch) != gFontDrawColor) {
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
                        *p = gTextDrawColor;
                    } else if (*p == 0) {
                        *p = gTextDrawColor;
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

/* sets one cell of the text map, `width` cells to a row */
void TextMapSet(s32 x, s32 y, s32 width, unsigned short cell) {
    s32 map = gTextWork;
    u16 *p;

    if (gTextMapUseSide == 1) {
        map = gTextSideBitmap;
    }
    p = (u16 *)(map + ((y * width) * 2) + (x * 2));
    *p = cell & 0xFFFF;
}
