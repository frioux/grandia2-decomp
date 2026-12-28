/* Parked: score 700 (740 with levers). Colour to hue, saturation and value; register copies differ. */
#include "common.h"
#include "battle.h"

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* A colour as hue (16 bits of a turn), saturation and value. */
void func_0010B408(u32 colour, s32 *hue, f32 *saturation, f32 *value) {
//P
    s32 r = colour & 0xFF;
    u32 g = (colour >> 8) & 0xFF;
    u32 b = (colour >> 16) & 0xFF;
//E
    s32 high;
    s32 delta;
    f32 h;

//{
    high = MAX(g, b);
    high = MAX(high, r);
//|
    high = MAX(r, (s32)MAX(g, b));
//|
    high = g < b ? b : g;
    if (high < r) {
        high = r;
    }
//}
//{
    delta = high - MIN(r, (s32)MIN(b, g));
//|
    delta = high - MIN((s32)MIN(b, g), r);
//|
    {
        s32 low = b < g ? b : g;

        if (r < low) {
            low = r;
        }
        delta = high - low;
    }
//}
    *value = (f32)high / 255.0f;
    if (high == 0 || delta == 0) {
        *saturation = 0.0f;
        *hue = 0;
        return;
    }
    *saturation = (f32)delta / (f32)high;
    if (b == high) {
        h = (f32)(s32)(g - r) / (f32)delta;
    } else if (g == high) {
        h = (f32)(s32)(r - b) / (f32)delta + 2.0f;
    } else if (r == high) {
        h = (f32)(s32)(b - g) / (f32)delta + 4.0f;
    }
    *hue = (s32)(h * 10922.6669921875f) & 0xFFFF;
}
