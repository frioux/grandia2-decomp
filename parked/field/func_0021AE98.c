/* score 3260 - 9 instructions more than the disc, so the shape of the code differs */
#include "common.h"

void func_0021AE98(s16 *p, f32 dx, f32 dy) {
    s32 code;
    s32 op;
    s32 scale;
    s32 x;
    s32 y;
    s32 limit;
    s32 low;
    s32 mode;
    s32 n;
    s32 head;
    s32 i;
    s32 j;
    s32 count;

    if (p == 0) {
        return;
    }
    for (code = *p++; code != 0xFF; code = *p++) {
        op = code & 0xFF;
        if (op < 8) {
            continue;
        }
        if (op < 0x10) {
            p++;
        } else if (op < 0x40) {
            p = p + *p + 1;
        } else {
            if (op == 0x40) {
                return;
            }
            if (op == 0x41) {
                scale = 0x100;
            } else if (op == 0x42) {
                scale = 0x400;
            }
            *(u16 *)(p - 1) |= 0x8000;
            x = dx * scale;
            y = dy * scale;
            p++;
            head = *(u16 *)p++;
            mode = head >> 14;
            n = head & 0x3FFF;
            limit = 10 * scale;
            low = -10 * scale;
            if (limit < p[3]) {
                y -= limit;
            }
            if (p[3] < low) {
                y += limit;
            }
            if (limit < p[2]) {
                x -= limit;
            }
            if (p[2] < low) {
                x += limit;
            }
            for (i = 0; i < n; i++) {
                count = p[0];
                if (count < 0) {
                    count = -count;
                }
                p += 2;
                *(u16 *)p += x;
                p++;
                *(u16 *)p += y;
                p += 2;
                *(u16 *)p += x;
                p++;
                *(u16 *)p += y;
                p++;
                for (j = 2; j < count; j++) {
                    p++;
                    *(u16 *)p += x;
                    p++;
                    *(u16 *)p += y;
                    p++;
                    p += mode;
                }
            }
        }
    }
}
