/* Parked: score 915. */
#include "common.h"

extern u8 D_00187C50[];
extern s32 gCardMessageRows;
extern u8 gCardPortShown;
extern void func_0017EB20(u8 *p, void *b, s32 c, s32 d);

void CardDrawMessage(u8 *text) {
    u8 line[0x40];
    u8 *out = line;
    s32 row = 1;
    s32 y = 4;


    while (*text != 0) {
        if ((s8)*text == '\n') {
            *out = 0;
            func_0017EB20(line, D_00187C50, y, 0x200);
            text++;
            out = line;
            y = row++ + 4;
        } else if ((s8)*text == '%' && (s8)text[1] == 'd') {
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
    func_0017EB20(line, D_00187C50, y, 0x200);
    gCardMessageRows = row;
}
