/* Parked: score 190 (140 with random search). Register of the character and the order of the
 * additions in the index. */
#include "common.h"

extern u16 *gFontCodeTable;

s32 FontSjisFromCode(u16 *out, u16 *in) {
    u16 c = *in;
    u16 index;
    s32 kind;
    u16 base = 0xFFE0;

    if (c >= 0x100) {
        index = ((c & 0xF00) >> 8) + 1;
        index = ((index * 0xD0) + base) + (c & 0xFF);
    } else {
        index = c - 0x20;
    }
    *out = gFontCodeTable[index];
    if (*out <= 0x889E) {
        kind = 2;
    } else {
        kind = !(*out > 0x989E) ? 3 : 4;
    }
    return kind;
}
