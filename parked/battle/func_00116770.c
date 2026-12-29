/* Parked: score 740. */
#include "common.h"

void TextGlyphBlitShadowed(u8 *glyphs, u16 *image, s32 offset, s32 width, f32 advance) {
    s32 row;
    s32 i;
    u8 pixel;

    image += offset;
    pixel = *glyphs++;
    for (row = 23; row >= 0; row--) {
        for (i = width; i > 0; i--) {
            if (pixel != 0) {
                *image = 0xFFFF;
            }
            image++;
            pixel = *glyphs++;
        }
        image += (u16)(s32)(advance - width);
    }
}
