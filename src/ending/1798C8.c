#include "common.h"

extern u16 *gFontCodeTable; /* character codes by number */

/* The font code of the character at `text`; returns which font it is in. */
s32 FontSjisFromCode(u16 *out, u16 *text) {
    u16 code;
    s32 font;

    if (*text >= 0x100) {
        u16 wide = 0xD0;
        code = (((*text & 0xF00) >> 8) + 1) * wide;
        font = (u16)(code + 0xFFE0);
        code = (*text & 0xFF) + font;
    } else {
        code = *text - 0x20;
    }
    *out = gFontCodeTable[code];
    if (*out <= 0x889E) {
        font = 2;
    } else {
        font = (*out <= 0x989E) ? 3 : 4;
    }
    return font;
}
