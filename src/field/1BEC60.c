#include "common.h"

typedef struct {
    u8 b;
    u8 g;
    u8 r;
    u8 a;
} __attribute__((aligned(4))) Color;

void func_001BEC60(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 > 0) {
        do {
            *var_a0 = arg2;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 > 0);
    }
}

/* hue in BAMS units to a light colour */
Color func_001BEC90(s32 unused, Color color, f32 hue) {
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
