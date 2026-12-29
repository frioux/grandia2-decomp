#include "common.h"

extern s32 gTextWork;
extern s32 gTextSideBitmap;
extern s32 gTextMapUseSide;

/* sets one cell of the text map, `width` cells to a row */
void TextMapSet(s32 x, s32 y, s32 width, unsigned short cell) {
    s32 map = gTextWork;
    u16 *p;

    if (gTextMapUseSide == 1) {
        map = gTextSideBitmap;
    }
    p = (u16 *)(map + ((y * width) * 2) + (x * 2));
    *p = cell & 0xFFFF;
}
