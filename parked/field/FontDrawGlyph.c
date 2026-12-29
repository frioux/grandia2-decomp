/* PARKED at score 1580: instruction for instruction the same length; the
 * glyph code and one address are kept in each other's registers, and the
 * glyph address is added up in another order. */
#include "common.h"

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

void FontDrawGlyph(s32 code, s32 pitch, s32 x, s32 y) {
    u16 c = code;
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
    volatile unsigned char new_var;
    if (x >= 504.0f) {
        gTextMapUseSide = 1;
        x = 0;
        y = (gTextFlags & 0x8000) ? (0x68) : (y);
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
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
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
        case 0x40:
        case 0x50:
        case 0x60:
        case 0x70:
        case 0x80:
        case 0x90:
        case 0xF0:
            gTextDrawColor = 0xFCCC;
            break;
    }
    if (c >= 0x100) {
        new_var = ((c & 0xFF) - 0x20) * (total >> 3);
        src = (gFontGlyphData + new_var) + ((((c & 0xF00) >> 8) + 1) * ((13 * (total >> 3)) * 16));
    } else {
        src = gFontGlyphData + ((c - 0x20) * (total >> 3));
    }
    work[0] = pitch;
    column = 0;
    i = 0;
    y *= pitch;
    if (gTextFlags & 2) {
        base = gTextLineBitmap;
        end = gTextLineBitmapEnd;
        p = (base + y) + x;
    } else
        if (gTextMapUseSide == 1) {
        do {
        }
        while (0);
        base = gTextSideBitmap;
        end = gTextLineBitmap;
        p = (base + y) + x;
    } else {
        base = gTextWork;
        end = gTextSideBitmap;
        p = (base + y) + x;
    }
    switch (gTextEdgeStyle) {
        case 0: {
            u16 *below = (p + pitch) + 1;
            under = p;
            drop = below;
        }
            break;
        case 1:
            drop = p + 2;
            under = p + (pitch * 2);
            break;
        default:
            under = p;
            drop = under;
            break;
    }
    while (total != 0) {
        bits = *(src++);
        for (j = 0; j < 8; j++) {
            if (bits & 0x80) {
                if ((p >= base) && (p < end)) {
                    *p = gFontDrawColor;
                }
                switch (gTextEdgeStyle) {
                    case 1:
                        if ((under >= gTextWork) && (under < gTextLineBitmapEnd)) {
                        *under = 0xF000;
                        if ((*(p - 1)) != gFontDrawColor) {
                            *(p - 1) = 0xF000;
                        }
                        if ((*(p + 1)) != gFontDrawColor) {
                            *(p + 1) = 0xF000;
                        }
                        if ((*(p - pitch)) != gFontDrawColor) {
                            *(p - pitch) = 0xF000;
                        }
                        if ((*(p + pitch)) != gFontDrawColor) {
                            *(p + pitch) = 0xF000;
                        }
                    }
                    case 0:
                        if ((drop >= gTextWork) && (drop < gTextLineBitmapEnd)) {
                        *drop = 0xF000;
                    }
                        break;
                }
            } else
                if ((p >= base) && (p < end)) {
                do {
                    if ((c == 0x20) || ((*p) == 0)) {
                        do {
                            *p = gTextDrawColor;
                        }
                        while (0);
                    }
                }
                while (0);
            }
            i++;
            bits <<= 1;
            if (i >= total) {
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
    }
}
