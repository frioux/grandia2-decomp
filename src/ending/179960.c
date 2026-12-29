#include "common.h"

extern u16 *gFontCodeTable;
extern s32 gFontCodeCount;

void FontCodeFromSjis(u16 *out, u16 *in) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < gFontCodeCount && gFontCodeTable[i] != 0; i++) {
        if (*in == gFontCodeTable[i]) {
            if (i < 0xD0) {
                *out = i + 0x20;
            } else {
                *out = (((i - 0xD0) / 0xD0 + 0xF0) << 8) | (i % 0xD0 + 0x20);
            }
            return;
        }
    }
}
