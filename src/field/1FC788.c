#include "common.h"

extern s32 gFieldImagePixels;

u16 FieldImagePixel(s32 arg0, s32 arg1) {
    s16 *temp_new;
    temp_new = (u8 *) ((((arg0 & 0xFF) + ((arg1 & 0xFF) << 8)) * 2) + gFieldImagePixels);
    return *temp_new;
}
