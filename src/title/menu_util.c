/* Small helpers of the menu: word fills and the rainbow's colours. */
#include "common.h"

typedef struct {
    u8 b;
    u8 g;
    u8 r;
    u8 a;
} __attribute__((aligned(4))) Color;

void MemFillWords(s32 *dest, s32 count, s32 value) {
    s32 *p;
    s32 n;

    p = dest;
    n = count;
    if (n > 0) {
        do {
            *p = value;
            n -= 1;
            p += 1;
        } while (n > 0);
    }
}

/* hue in BAMS units to a light colour */
Color ColorFromHue(s32 unused, Color color, f32 hue) {
    s32 t;
    s32 again;

    color.a = 0xFF;
    if (hue < 65536.0f / 3.0f) {
        t = hue / (65536.0f / 3.0f) * 128.0f;
        color.r = 0xFF;
        color.g = t + 0x7F;
        color.b = ~t;
    } else if (hue < 65536.0f * 2.0f / 3.0f) {
        t = (hue - 65536.0f / 3.0f) / (65536.0f / 3.0f) * 128.0f;
        color.r = ~t;
        color.g = 0xFF;
        color.b = t + 0x7F;
    } else {
        t = again = (hue - 65536.0f * 2.0f / 3.0f) / (65536.0f / 3.0f) * 128.0f;
        color.r = t + 0x7F;
        color.g = ~again;
        color.b = 0xFF;
    }
    return color;
}
