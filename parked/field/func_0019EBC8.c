/* PARKED at score ~260: the order of the low byte and the row multiply. */
#include "common.h"

extern u8 (*D_00236E74)[2]; /* two bytes per glyph: blank columns left and right */

void func_0019EBC8(u16 *code, s32 *left, s32 *right) {
    s32 glyph;

    if (*code >= 0x100) {
        u16 wide = 0xD0;

        do {
        } while (0);
        glyph = (*code & 0xFF) + ((((*code & 0xF00) >> 8) + 1) * wide - 0x20);
    } else {
        glyph = *code - 0x20;
    }
    *left = D_00236E74[glyph][0];
    *right = D_00236E74[glyph][1];
}
