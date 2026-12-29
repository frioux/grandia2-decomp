#include "common.h"

extern u8 gTextHalfWidth;

u8 FontIsHalfWidth(u16);
void FontGlyphMargins(u16 *, s32 *, s32 *);

void TextMeasure(u8 *p, s32 *x, u32 count) {
    u16 code;
    s32 left;
    s32 width;
    u32 i;
    u8 *s;

    if (count != 0) {
        s = p;
        for (i = 0; i < count; i++) {
            code = *s++;
            if (*s >= 0xF0) {
                code += *s++ << 8;
            }
            FontGlyphMargins(&code, &left, &width);
            gTextHalfWidth = FontIsHalfWidth(code);
            if (*x != 0) {
                *x -= left;
            }
            if (gTextHalfWidth == 0) {
                if ((u32)(left + width + 3) >= 0x18) {
                    *x += 0x18;
                } else {
                    *x += 3 + (left + width);
                }
            } else {
                if ((u32)(left + width + 3) >= 0xE) {
                    *x += 0xE;
                } else {
                    *x += 3 + (left + width);
                }
            }
        }
    }
}
