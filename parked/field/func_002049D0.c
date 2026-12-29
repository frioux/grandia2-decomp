#include "common.h"

extern s32 gMenuCellColumnCount;
extern u8 D_002372A4;
extern u8 gMenuTextTexList[];
extern void TextDrawSjisProportional(u8 *, u8 *, s32, s32);

/* draws a menu text line by line, putting the chosen number at each "%d" */
s32 SaveTextLinesDraw(u8 *text) {
    u8 line[0x40];
    u8 *out = line;
    s32 lines = 0;
    s32 next = 1;
    u8 c;

    for (c = *text; c != 0; c = *text) {
        if ((s8) c == '\n') {
            *out = 0;
            TextDrawSjisProportional(line, gMenuTextTexList, lines, 0x200);
            text++;
            out = line;
            lines = next;
            next = lines + 1;
        } else {
            if ((s8) c == '%' && text[1] == 'd') {
                text += 2;
                *out = D_002372A4 + '1';
            } else {
                *out = c;
                text++;
            }
            out++;
        }
    }
    *out = 0;
    TextDrawSjisProportional(line, gMenuTextTexList, lines, 0x200);
    gMenuCellColumnCount = next;
    return next;
}
