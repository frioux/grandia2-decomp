#include "common.h"

extern u16 *titleTextWork;
extern u16 *gTextTileMap;
extern s32 gTextMapSelect;

void TextMapSet(s32 x, s32 y, s32 stride, u16 color) {
    u16 *buffer = titleTextWork;
    u16 *temp_new;
    if (gTextMapSelect == 1) {
        buffer = gTextTileMap;
    }
    temp_new = (u16 *) ((((u8 *) buffer) + ((y * stride) * 2)) + (x * 2));
    *temp_new = color;
}
