/* Parked: score 120. All but one instruction: the character's copy is a plain move there, an "andi 0xff" here. */
#include "common.h"

extern u8 *D_0016CC08;      /* two bytes a glyph: its left edge and its width */

/* Length of the first line of text that is at most `limit` wide. */
s32 func_00117700(u8 *text, s32 length, s32 limit) {
    s32 count = 0;
    s32 width = 0;
    s32 fit;
    u8 *widths;
    u8 c;
    s32 glyph;

    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        text++;
        length--;
        count++;
    }
    fit = count;
    if (length > 0) {
        widths = D_0016CC08;
        do {
            if (*text != 0) {
                if (length >= 2 && text[1] >= 0xF0) {
                    width += 24;
                    text++;
                    length--;
                    count++;
                } else {
                    glyph = *text;
                    c = glyph;
                    glyph = (glyph - ' ') * 2 + 1;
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
