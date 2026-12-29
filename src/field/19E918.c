#include "common.h"

void FieldHeapFree(s32 buffer);
extern s32 gFontGlyphData;
extern u16 *gFontCharCodes; /* character codes by number */
extern s32 gFontGlyphMargins;
extern s32 gTextWork;

/* frees the text bitmap, and the font too when `font` is set */
void TextFree(s32 font) {
    if (font != 0) {
        FieldHeapFree(gFontGlyphData);
        FieldHeapFree((s32)gFontCharCodes);
        FieldHeapFree(gFontGlyphMargins);
    }
    FieldHeapFree(gTextWork);
}

extern u8 gMsgWideFont;   /* the text is single byte */

/* The font code of the character at `text`; returns which font it is in. */
s32 FontCodeFromChar(u16 *out, u16 *text) {
    u16 code;
    s32 font;
    if ((*text) >= 0x100) {
        u16 wide = 0xD0;
        code = ((((*text) & 0xF00) >> 8) + 1) * wide;
        font = (u16) (code + 0xFFE0);
        code = ((*text) & 0xFF) + font;
    } else {
        code = *text;
    }
    if (gMsgWideFont == 0) {
        *out = gFontCharCodes[code];
        if ((*out) <= 0x889E) {
            font = 2;
        } else {
            font = ((*out) <= 0x989E) ? 3 : 4;
        }
    } else {
        *out = code;
        font = 1;
    }
    return font;
}
