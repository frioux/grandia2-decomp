#include "common.h"

/* The columns a narrow character uses of its 24. */
typedef struct {
    u8 left;
    u8 width;
} GlyphSpan;

extern u8 *btlFontData;
extern GlyphSpan *btlFontSpans;

/* One pixel, from the byte's top bit. */
#define BIT(out, bits) *out++ = (bits & 0x80) ? 0xFF : 0

/* Unpacks a character's 24 rows of 24 bits to a byte per pixel. The narrow ones
 * (0x20 to 0xEF) are cut to their columns, with three empty ones before.
 * Returns the width. */
s32 TextGlyphDecode(u16 code, u8 *out) {
    u8 *glyph = btlFontData;
    s32 width = 24;
    s32 left;
    s32 y;
    s32 i;
    u8 bits;

    if (code >= 0x20 && code < 0xF0) {
        s32 index = code - 0x20;
        GlyphSpan *span = &btlFontSpans[index];

        left = span->left;
        width = span->width;
        glyph += index * 72;
        for (y = 24; y > 0; y--) {
            for (i = 3; i > 0; i--) {
                *out++ = 0;
            }
            if (left >= 16) {
                glyph += 2;
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            } else if (left >= 8) {
                glyph++;
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 16; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            } else {
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 8; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 16; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            }
        }
        width += 3;
    } else {
        s32 y;

        if (code >= 0xF000) {
            glyph += ((((code & 0xFF00) - 0xF000) >> 8) * 0xD0 + (code & 0xFF) + 0xB0) * 72;
        } else {
            glyph += 0x288;
        }
        for (y = 24; y > 0; y--) {
            u8 bits;

            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
        }
    }
    return width;
}
