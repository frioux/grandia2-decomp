#include "common.h"

extern u8 titleCardTextTexList[];
extern s32 gCardMessageRows;
extern u8 gCardPortShown;
extern void TextDrawSjisProportional();

s32 CardDrawMessage(u8 *text) {
    u8 line[0x40];
    u8 *out = line;
    s32 row = 0;
    while ((*text) != 0) {
        if (((s8) (*text)) == '\n') {
            *out = 0;
            TextDrawSjisProportional(line, titleCardTextTexList, row + 4, 0x200);
            row += 1;
            out = line;
            text++;
        } else if ((((s8) (*text)) == '%') && (((s8) text[1]) == 'd')) {
            text += 2;
            *out = gCardPortShown + '1';
            out++;
        } else {
            *out = *text;
            text++;
            out++;
        }
    }
    *out = 0;
    TextDrawSjisProportional(line, titleCardTextTexList, row + 4, 0x200);
    row++;
    gCardMessageRows = row;
    return row;
}
