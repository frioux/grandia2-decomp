/* Parked: score 3095. The font's glyph decoder; register allocation and the widest path's loop differ. */
#include "common.h"

extern u8 *btlFontData;
extern u8 *btlFontSpans;

s32 TextGlyphDecode(u16 code, u8 *out) {
    u8 *glyph = btlFontData;
    s32 width = 0x18;
    s32 c = code - 0x20;
    s32 left;
    s32 end;
    s32 x;
    s32 y;
    s32 i;
    s32 i_b;
    u8 bits;
    if ((u16)c < 0xD0) {
        width = btlFontSpans[(c * 2) + 1];
        left = btlFontSpans[c * 2];
        glyph += c * 0x48;
        for (y = 0x18; y > 0; y--) {
            for (i_b = 3; i_b > 0; i_b--) {
                *(out++) = 0;
            }
            do {
                if (left >= 0x10) {
                    glyph += 2;
                    bits = (*glyph) << left;
                    glyph++;
                    do {
                    }
                    while (0);
                    end = left + width;
                    for (x = left; (x < end) && (x < 0x18); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                } else
                    if (left >= 8) {
                    glyph++;
                    bits = (*glyph) << left;
                    end = left;
                    end += width;
                    for (x = left; (x < end) && (x < 0x10); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                    glyph++;
                    bits = *glyph;
                    for (; (x < end) && (x < 0x18); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                    glyph++;
                } else {
                    bits = (*glyph) << left;
                    end = left + width;
                    for (x = left; (x < end) && (x < 8); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                    glyph++;
                    bits = *glyph;
                    for (; (x < end) && (x < 0x10); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                    glyph++;
                    bits = *glyph;
                    for (; (x < end) && (x < 0x18); x++) {
                        *(out++) = (bits & 0x80) ? (0xFF) : (0);
                        bits <<= 1;
                    }
                    glyph++;
                }
            }
            while (0);
        }
        do {
        }
        while (0);
        return width + 3;
    }
    if (code >= 0xF000) {
        glyph += ((((((code & 0xFF00) - 0xF000) >> 8) * 0xD0) + (code & 0xFF)) + 0xB0) * 0x48;
    } else {
        glyph += 0x288;
    }
    for (i = 0x18; i > 0; i--) {
        bits = *glyph;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        glyph++;
        bits = *glyph;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        glyph++;
        bits = *glyph;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        bits <<= 1;
        *(out++) = (bits & 0x80) ? (0xFF) : (0);
        glyph++;
    }
    return width;
}
