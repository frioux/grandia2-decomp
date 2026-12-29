#include "common.h"

extern u16 *D_00236E70;
extern s32 D_00236E88;

void FontCodeFromSjis(u16 *out, u16 *in) {
    s32 i;

    *out = 0xF030;
    for (i = 0; i < D_00236E88 && D_00236E70[i] != 0; i++) {
        if (*in == D_00236E70[i]) {
            if (i < 0xD0) {
                *out = i + 0x20;
            } else {
                *out = (((i - 0xD0) / 0xD0 + 0xF0) << 8) | (i % 0xD0 + 0x20);
            }
            return;
        }
    }
}
