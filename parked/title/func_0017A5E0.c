/* Parked: score 415. */
#include "common.h"

extern u8 D_00187C50[];
extern s32 D_00187B50;
extern u8 D_00187B54;
extern void func_0017EB20();

void func_0017A5E0(u8 *text) {
    u8 line[0x40];
    u8 *out = line;
    s32 row = 1;
    while ((*text) != 0) {
        if (((s8) (*text)) == '\n') {
            *out = 0;
            func_0017EB20(line, D_00187C50, (row++) + 4, 0x200);
            do {
                text++;
            }
            while (0);
            out = line;
        } else
            if ((((s8) (*text)) == '%') && (((s8) text[1]) == 'd')) {
            text += 2;
            *out = D_00187B54 + '1';
            out++;
        } else {
            *out = *text;
            text++;
            out++;
        }
    }
    *out = 0;
    func_0017EB20(line, D_00187C50, (row++) + 4);
    D_00187B50 = row;
}
