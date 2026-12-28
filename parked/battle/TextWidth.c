/* Parked: score 1495. */
#include "common.h"

extern u8 *D_0016CC08;

s32 TextWidth(u8 *text, s32 len) {
    s32 width = 0;
    u8 c;
    for (;; len--) {
        if (len <= 0) {
            break;
        }
        c = *text;
        if (c == 0) {
            text++;
            continue;
        }
        if ((c == 0x20) && (text[1] < 0xF0)) {
            text++;
            continue;
        }
        break;
    }
    if (len > 0) {
        do {
            c = *text;
            do {
            }
            while (0);
            if (c != 0) {
                if ((len >= 2) && (text[1] >= 0xF0)) {
                    width += 0x1;
                    len--;
                    text++;
                } else {
                    width = (width + 3) + D_0016CC08[((c - 0x20) * 2) + 1];
                }
            }
            len--;
            text++;
        }
        while (len > 0);
    }
    return (text[-1] >= 0xF0) ? (width) : (width + 3);
}
