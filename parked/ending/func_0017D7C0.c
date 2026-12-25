#include "common.h"

extern u8 *func_0017D760(u16);

s32 func_0017D7C0(s32 page, char *out) {
    s32 current = 0;
    s32 lines = 0;
    u8 *text;
    u8 *start;
    s32 length;
    u8 c;

    text = func_0017D760(0x1000);
    if (text != (u8 *)-1) {
        if (*text < 3) {
            *out = 0;
            return 0;
        }
        text += 2;
        length = 1;
        start = text;
        while (1) {
            c = *text;
            if (current == page && c < 0x20) {
                lines++;
            }
            text++;
            if (c == 0x1F) {
                if (current == page) {
                    break;
                }
                current++;
                start = text;
                length = 1;
            }
            if (c == 0x17) {
                if (*text++ == 0) {
                    break;
                }
            }
            length++;
        }
        length--;
        (*(void (**)(char *, u8 *, s32))0x1019A0)(out, start, length);
        out[length] = 0;
    } else {
        *out = 0;
    }
    return lines;
}
