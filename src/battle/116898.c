#include "common.h"
#include "slots.h"

typedef struct {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 stride;
} Rect00116878;

extern s32 TextWidth(u8 *, s32);
extern s32 TextGlyphDecode(s32, void *);
extern void TextGlyphBlitShadowed(void *, void *, s32, s32, f32);
extern void TextGlyphBlit(void *, void *, s32, s32, f32);
extern void UtilFillWords(void *, s32, s32);

#define ALLOC (*(void *(**)(s32))memAllocSlot)

/* Draws a line of text into a texture. The low byte of flags is the length;
 * 0x100 keeps it left aligned, 0x200 makes it wide and 0x400 shadowed. */
void TextRender(u8 *text, void *texture, s32 flags) {
    Rect00116878 rect;
    u8 *image;
    u8 *glyph;
    s32 wide;
    s32 length;
    s32 count;
    s32 x;
    s32 width;

    wide = flags & 0x200;
    if (wide) {
        image = ALLOC(0x8000);
        UtilFillWords(image, 0x2000, 0);
    } else {
        image = ALLOC(0x4000);
        UtilFillWords(image, 0x1000, 0);
    }
    glyph = ALLOC(0x240);
    length = flags & 0xFF;
    x = 0;
    count = length;
    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        length--;
        text++;
    }
    if (!(flags & 0x100)) {
        x = count * 12 - TextWidth(text, length);
    }
    for (; length > 0; length--, text++) {
        if (*text != 0) {
            if (length >= 2 && text[1] >= 0xF0) {
                width = *text | (text[1] << 8);
                length--;
                text++;
                TextGlyphDecode(width, glyph);
                if (flags & 0x400) {
                    TextGlyphBlitShadowed(glyph, image, x, 0x18, wide ? 512.0f : 256.0f);
                } else {
                    TextGlyphBlit(glyph, image, x, 0x18, wide ? 512.0f : 256.0f);
                }
                x += 0x18;
            } else {
                width = TextGlyphDecode(*text, glyph);
                if (flags & 0x400) {
                    TextGlyphBlitShadowed(glyph, image, x, width, wide ? 512.0f : 256.0f);
                } else {
                    TextGlyphBlit(glyph, image, x, width, wide ? 512.0f : 256.0f);
                }
                x += width;
            }
        }
    }
    memFree(glyph);
    if (wide) {
        rect.stride = rect.width = 0x200;
    } else {
        rect.stride = rect.width = 0x100;
    }
    rect.height = 0x20;
    rect.unk8 = 0;
    rect.unkC = 0;
    rect.unk10 = 0;
    rect.unk14 = 0;
    ((void (*)(void *, void *, s32, Rect00116878 *)) *(s32 *)njReLoadRectangleTexturePartNumSlot)(texture, image, 0x40000000, &rect);
    memFree(image);
}
