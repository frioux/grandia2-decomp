#include "common.h"

extern u8 *btlFontSpans;      /* two bytes a glyph: its left edge and its width */

/* Width of a line of text, without the spaces it starts with. */
s32 TextWidth(u8 *text, s32 length) {
    s32 width = 0;
    s32 glyph;

    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        text++;
        length--;
    }
    for (; length > 0; length--, text++) {
        if (*text != 0) {
            if (length >= 2 && text[1] >= 0xF0) {
                text++;
                length--;
                width += 24;
            } else {
                glyph = (*text - ' ') * 2 + 1;
                width += btlFontSpans[glyph] + 3;
            }
        }
    }
    return text[-1] >= 0xF0 ? width : width + 3;
}
