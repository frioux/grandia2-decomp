/* Measuring a line of text and fitting it to a width. */
#include "common.h"

typedef struct {
    u8 left;
    u8 width;
} GlyphSpan;

extern GlyphSpan *btlFontSpans;

/* two bytes a glyph: its left edge and its width */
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
                width += ((u8 *)btlFontSpans)[glyph] + 3;
            }
        }
    }
    return text[-1] >= 0xF0 ? width : width + 3;
}

/* two bytes a glyph: its left edge and its width */
/* Length of the first line of text that is at most `limit` wide. */
s32 TextLineFit(u8 *text, s32 length, s32 limit) {
    s32 count = 0;
    s32 width = 0;
    s32 fit;
    u8 *widths;
    s32 raw;
    s16 c;
    s32 glyph;

    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        text++;
        length--;
        count++;
    }
    fit = count;
    if (length > 0) {
        widths = (u8 *)btlFontSpans;
        do {
            if (*text != 0) {
                if (length >= 2 && text[1] >= 0xF0) {
                    width += 24;
                    text++;
                    length--;
                    count++;
                } else {
                    raw = *text;
                    glyph = (raw - ' ') * 2 + 1;
                    c = raw;
                    if (c == ' ') {
                        fit = count;
                    }
                    width += widths[glyph] + 3;
                    if (c == '|') {
                        fit = count + 1;
                        break;
                    }
                    if (width >= limit) {
                        break;
                    }
                    if (c == '/') {
                        fit = count + 1;
                    }
                    if (c == '-' && length >= 2 && (u32)(text[1] - '0') >= 10) {
                        fit = count + 1;
                    }
                }
            }
            if (width >= limit) {
                break;
            }
            text++;
            length--;
            count++;
        } while (length > 0);
    }
    return length <= 0 ? count : fit;
}
