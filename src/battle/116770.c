#include "common.h"

/* Copies a glyph of 24 rows into a 16-bit image: its set pixels in white. */
void TextGlyphBlitShadowed(u8 *glyph, u16 *image, s32 offset, s32 width, f32 stride) {
    s32 row;
    s32 n;

    image += offset;
    for (row = 24; row > 0; row--) {
        for (n = width; n > 0; n--) {
            if (*glyph++ != 0) {
                *image = 0xFFFF;
            }
            image++;
        }
        image += (u16)(stride - width);
    }
}
