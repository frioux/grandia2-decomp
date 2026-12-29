/* Parked: score 320. */
#include "common.h"

extern u16 *gFontCodeTable;

s32 FontSjisFromCode(u16 *out, u16 *text) {
    u16 c = *text;
    u16 index;
    u16 code;
    s32 kind;
    u16 base = 0xFFE0;
    if (c >= 0x100) {
        index = ((c & 0xF00) >> 8) + 1;
        index = ((index * 0xD0) + base) + (c & 0xFF);
    } else {
        index = c - 0x20;
    }
    code = (*out = gFontCodeTable[index]);
    if (code <= 0x889E) {
        kind = 2;
    } else {
        kind = (code <= 0x989E) ? (3) : (4);
    }
    return kind;
}
