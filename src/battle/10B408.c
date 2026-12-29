#include "common.h"

/* Splits a colour into hue (an angle, 0x10000 a turn), saturation and value. */
void func_0010B408(u32 colour, s32 *hue, f32 *saturation, f32 *value) {
    s32 r = colour & 0xFF;
    u32 g = (colour >> 8) & 0xFF;
    u32 b = (colour >> 16) & 0xFF;
    s32 high;
    s32 low;
    s32 delta;
    f32 h;

    high = (s16)g;
    if (high < b) {
        high = b;
    }
    if (high < r) {
        high = r;
    }
    low = b < g ? b : g;
    if ((s16)r < low) {
        low = (s16)r;
    }
    *value = high / 255.0f;
    delta = high - low;
    if (high == 0 || delta == 0) {
        *saturation = 0.0f;
        *hue = 0;
        return;
    }
    *saturation = (f32)delta / (f32)high;
    if ((s16)b == high) {
        h = (f32)(s32)(g - (s16)r) / (f32)delta;
    } else if (g == high) {
        h = (f32)((s16)r - (s16)b) / (f32)delta + 2.0f;
    } else if (r == high) {
        h = (f32)(s32)(b - g) / (f32)delta + 4.0f;
    }
    *hue = (s32)(h * 10922.6669921875f) & 0xFFFF;
}
