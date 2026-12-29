/* score 260 - which of the constants of the code tests are kept in registers */
#include "common.h"

/* moves the points of a chunk list by (dx, dy) */
void func_0021AE98(s16 *p, f32 dx, f32 dy) {
    s32 code;
    s32 scale;
    s32 x;
    s32 y;
    s32 n;
    s32 mode;
    s32 i;
    s32 j;
    s32 count;
    u16 head;

    if (p == NULL) {
        return;
    }
    while ((code = *p++) != 0xFF) {
        code &= 0xFF;
        if (code < 8) {
            continue;
        }
        if (code < 0x10) {
            p++;
            continue;
        }
        if (code < 0x40) {
            p += *p + 1;
            continue;
        }
        do {
            if (code == 0x40) {
                return;
            }
            if (code == 0x41) {
                scale = 0x100;
                break;
            }
            if (code == 0x42) {
                scale = 0x400;
            }
        } while (0);
        *(u16 *) (p - 1) |= 0x8000;
        x = dx * scale;
        y = dy * scale;
        p++;
        head = *(u16 *) p++;
        n = head & 0x3FFF;
        mode = head >> 14;
        if (p[2] > (10 * scale)) {
            x -= 10 * scale;
        }
        if (p[2] < (-10 * scale)) {
            x += 10 * scale;
        }
        if (p[3] > (10 * scale)) {
            y -= 10 * scale;
        }
        if (p[3] < (-10 * scale)) {
            y += 10 * scale;
        }
        for (i = 0; i < n; i++) {
            count = -*p;
            if (*p >= 0)
                count = *p;
            p += 2;
            *(u16 *) p += x;
            p++;
            *(u16 *) p += y;
            p += 2;
            *(u16 *) p += x;
            p++;
            *(u16 *) p += y;
            p++;
            for (j = 2; j < count; j++) {
                p++;
                *(u16 *) p += x;
                p++;
                *(u16 *) p += y;
                p++;
                p += mode;
            }
        }
    }
}
