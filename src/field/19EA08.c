#include "common.h"

extern u16 *gFontCharCodes;
extern s32 gFontCharCount;

void FontCodeFromSjis(u16 *out, u16 *in) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < gFontCharCount && gFontCharCodes[i] != 0; i++) {
        if (*in == gFontCharCodes[i]) {
            if (i < 0xD0) {
                *out = i + 0x20;
            } else {
                *out = (((i - 0xD0) / 0xD0 + 0xF0) << 8) | (i % 0xD0 + 0x20);
            }
            return;
        }
    }
}
