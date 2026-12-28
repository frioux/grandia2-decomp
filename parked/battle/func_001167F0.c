/* Parked: score 1220. */
#include "common.h"
#include "battle.h"

/* Writes 24 rows of a one-bit glyph, and a shadow of it, into a picture of
 * 16-bit pixels `stride` wide. */
void func_001167F0(u8 *glyph, u16 *pixels, s32 offset, s32 width, f32 stride) {
    u16 *shadow;
    s32 row;
    s32 n;
    u32 bit;

    pixels += offset;
    bit = *glyph++;
    shadow = pixels + (s32)stride + 2;
    for (row = 24; row > 0;) {
        n = width;
        row--;
        while (n > 0) {
            n--;
            if (bit != 0) {
                *pixels = 0xFFFF;
                *shadow = 0xF000;
            }
            pixels++;
            shadow++;
            bit = *glyph++;
        }
        pixels += (u16)(s32)(stride - (f32)width);
        shadow += (u16)(s32)(stride - (f32)width);
    }
}
