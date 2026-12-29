#include "common.h"

s32 FontIsHalfWidth(s32 code) {
    return (u32) (code & 0xFFFF) < 0x100U;
}

extern u8 (*gFontGlyphMargins)[2]; /* two bytes per glyph: blank columns left and right */

/* Returns the blank columns on each side of the glyph of `code`. */
void FontGlyphMargins(u16 *code, s32 *left, s32 *right) {
    s32 glyph;
    s32 base;

    if (*code >= 0x100) {
        u16 wide = 0xD0;

        glyph = (((*code & 0xF00) >> 8) + 1) * wide;
        base = 0x20;
        base = glyph - base;
        glyph = base + (*code & 0xFF);
    } else {
        glyph = *code - 0x20;
    }
    *left = gFontGlyphMargins[glyph][0];
    *right = gFontGlyphMargins[glyph][1];
}
