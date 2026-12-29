/* score 135. Only the first character differs: the disc loads it into c and copies it to ch, here the other way round. */
#include "common.h"

extern s32 gMenuCellColumnCount;
extern u8 D_002372A4;
extern u8 gMenuTextTexList[];
extern void TextDrawSjisProportional(s8 *, u8 *, s32, s32);

/* draws a menu text line by line, putting the chosen number at each "%d" */
s32 SaveTextLinesDraw(u8 *text) {
    s8 line[0x40];
    s8 *out = line;
    s32 lines = 0;
    u8 c;
    u8 ch;

    for (c = ch = *text; ch != 0; ch = c = *text) {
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
