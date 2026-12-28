/* Parked: score 845. */
#include "common.h"

typedef struct {
    u8 left;
    u8 width;
} Glyph00117700;

extern Glyph00117700 *D_0016CC08;

/* The number of characters of `text` to put on a line `limit` pixels wide:
 * a break is taken after a space, a slash or a hyphen not before a digit. */
s32 func_00117700(u8 *text, s32 length, s32 limit) {
    s32 count = 0;
    s32 width = 0;
    s32 fit;
    Glyph00117700 *widths;
    u8 c;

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
                    c = *text;
                    width += 3;
                    if (c == ' ') {
                        fit = count;
                    }
                    {
                        s32 glyph = c - ' ';
                        width += widths[glyph].width;
                    }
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
    return length > 0 ? fit : count;
}
