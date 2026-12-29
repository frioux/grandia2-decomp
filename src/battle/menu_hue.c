#include "common.h"

typedef struct {
    u8 b;
    u8 g;
    u8 r;
    u8 a;
} __attribute__((aligned(4))) Color;


/* The colour of a hue (0x10000 to the turn), light. A file of its own: the
   callers see another signature than this one (the returned colour is its
   hidden first argument). */
Color BtlMenuHueColor(s32 unused, Color color, f32 hue) {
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
