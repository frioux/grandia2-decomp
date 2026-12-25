/* Score 75: v0 and v1 are swapped in the third branch. */
#include "common.h"

typedef struct {
    u8 b;
    u8 g;
    u8 r;
    u8 a;
} __attribute__((aligned(4))) Color;

/* hue in BAMS units to a light colour */
Color func_001BEC90(s32 unused, Color color, f32 hue) {
    s32 t;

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
        t = (hue - 65536.0f * 2.0f / 3.0f) / (65536.0f / 3.0f) * 128.0f;
//P
        color.r = t + 0x7F;
        color.g = ~t;
        color.b = 0xFF;
//E
    }
    return color;
}
