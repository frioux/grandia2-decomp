/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A4DF0(s8 *);

void func_002A5208(u32 value) {
    s8 text[16];
    s8 *p;
    s32 i, digit;

    p = text;
    i = 7;
    do {
        digit = (value >> (i * 4)) & 0xF;
        if (digit < 10) digit += '0'; else digit += 'W';
        *p = digit;
        i--;
        p++;
    } while (i >= 0);
    *p = 0;
    func_002A4DF0(text);
}
