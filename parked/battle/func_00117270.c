/* Parked: score 40. */
#include "common.h"
#include "slots.h"

#pragma nosched
typedef struct  {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Surface00117270;
extern void UtilFillWords(void *, s32, s32);
extern s32 TextGlyphDecode(s32, void *);
extern void TextGlyphBlitShadowed(void *, void *, s32, s32, f32);

s32 TextGlyphTextureLoad(u16 text, void *tex, s32 width) {
    void *image;
    void *buffer;
    s32 len;
    s32 size;
    Surface00117270 surface;
    image = (*((void *(**)(s32)) memAllocSlot))(0x800);
    UtilFillWords(image, 0x200, 0);
    buffer = (*((void *(**)(s32)) memAllocSlot))(0x240);
    len = TextGlyphDecode(text, buffer);
    size = len + 1;
    TextGlyphBlitShadowed(buffer, image, 0, len, 32.0f);
    (*((s32 (**)(void *)) memFreeSlot))(buffer);
    surface.height = 0x20;
    surface.width = size;
    if (width & 1) {
        surface.unk8 = width + 1;
        surface.unk10 = 1;
    } else {
        surface.unk8 = width;
        surface.unk10 = 0;
    }
    surface.unkC = 0;
    surface.unk18 = 0x20;
    surface.unk14 = 0;
    (*((void (**)(void *, void *, s32, Surface00117270 *)) njReLoadRectangleTexturePartNumSlot))(tex, image, 0x40000000, &surface);
    memFree(image);
    return size;
}
