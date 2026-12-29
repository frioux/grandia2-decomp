#include "common.h"

/* As func_00116770, with a shadow two pixels to the right and two rows down. */
void func_001167F0(u8 *glyph, u16 *image, s32 offset, s32 width, f32 stride) {
    u16 *shadow;
    s32 row;
    s32 n;

    image += offset;
    shadow = image + ((s32)stride * 2 + 2);
    for (row = 24; row > 0; row--) {
        for (n = width; n > 0; n--) {
            if (*glyph++ != 0) {
                *image = 0xFFFF;
                *shadow = 0xF000;
            }
            image++;
            shadow++;
        }
        image += (u16)(stride - width);
        shadow += (u16)(stride - width);
    }
}
