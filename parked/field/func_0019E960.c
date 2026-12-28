/* PARKED at score 340: register allocation and instruction order differ. */
#include "common.h"

/* PARKED at score 440: the multiply by 0xD0 is built differently and the 3/4 result swaps registers. */

extern u8 D_00236DF8;   /* the text is single byte */
extern u16 *D_00236E70; /* character codes by number */

/* The font code of the character at `text`; returns which font it is in. */
s32 func_0019E960(u16 *out, u16 *text) {
    u16 code;
    s32 font;
    if ((*text) >= 0x100) {
        u16 wide = 0xD0;
        do {
        }
        while (0);
        code = ((*text) & 0xFF) + ((u16) ((((((*text) & 0xF00) >> 8) + 1) * wide) + 0xFFE0));
    } else {
        code = *text;
    }
    if (D_00236DF8 == 0) {
        *out = D_00236E70[code];
        if ((*out) <= 0x889E) {
            font = 2;
        } else {
            font = ((*out) <= 0x989E) ? (4) : (3);
        }
    } else {
        *out = code;
        font = 1;
    }
    return font;
}
