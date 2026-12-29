#include "common.h"

extern s32 gMenuCellColumnCount;
extern u8 D_002372A4;
extern u8 gMenuTextTexList[];
extern void TextDrawSjisProportional(s8 *, u8 *, s32, s32);

/* draws a menu text line by line, putting the chosen number at each "%d" */
s32 SaveTextLinesDraw(u8 *text) {
    s8 line[0x40];
    s8 *out;
    s32 lines;
    u8 c;
    u8 ch;

    c = *text;
    lines = 0; /* matching quirk: between c and its copy */
    ch = c;
    out = line;
    for (; ch != 0; c = ch = *text) {
        if ((s8)ch == '\n') {
            *out = 0;
            TextDrawSjisProportional(line, gMenuTextTexList, lines, 0x200);
            text++;
            lines++;
            out = line;
        } else {
            if ((s8)ch == '%' && ((s8 *)text)[1] == 'd') {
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
    lines++;
    gMenuCellColumnCount = lines;
    return lines;
}
