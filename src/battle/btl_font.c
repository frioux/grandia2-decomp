/* The battle's font: loading it, decoding glyphs and rendering text into textures. */
#include "common.h"
#include "slots.h"

#define ALLOC (*(void *(**)(s32))memAllocSlot)
#define BIT(out, bits) *out++ = (bits & 0x80) ? 0xFF : 0

typedef struct {
    u8 pad0[0x210];
    s32 unk210;
} Unk00161804;

/* The columns a narrow character uses of its 24. */
typedef struct {
    u8 left;
    u8 width;
} GlyphSpan;

typedef struct {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 stride;
} Rect00116878;

typedef struct {
    s32 width;
    s32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Surface00117270;

extern s32 btlStartMode;
extern Unk00161804 *btlHandoff;
extern s32 ArchiveRead(s32, s32, s32);
extern u8 *btlFontData;
extern GlyphSpan *btlFontSpans;
extern s32 TextWidth(u8 *, s32);
extern void UtilFillWords(void *, s32, s32);

s32 TextGlyphDecode(u16 code, u8 *out);

void TextFontLoad(void) {
    if (btlStartMode == 0) {
        btlFontData = (u8 *)ArchiveRead(2, 3, 0);
        if (btlFontData == 0) {
            return;
        }
    } else {
        btlFontData = btlHandoff->unk210;
    }
    btlFontSpans = (GlyphSpan *)ArchiveRead(2, 4, 0);
}

void BtlFontStub(void) {
}

/* Copies a glyph of 24 rows into a 16-bit image: its set pixels in white. */
void TextGlyphBlitPlain(u8 *glyph, u16 *image, s32 offset, s32 width, f32 stride) {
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

/* As TextGlyphBlitPlain, with a shadow two pixels to the right and two rows down. */
void TextGlyphBlitWithShadow(u8 *glyph, u16 *image, s32 offset, s32 width, f32 stride) {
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
                    TextGlyphBlitPlain(glyph, image, x, 0x18, wide ? 512.0f : 256.0f);
                } else {
                    TextGlyphBlitWithShadow(glyph, image, x, 0x18, wide ? 512.0f : 256.0f);
                }
                x += 0x18;
            } else {
                width = TextGlyphDecode(*text, glyph);
                if (flags & 0x400) {
                    TextGlyphBlitPlain(glyph, image, x, width, wide ? 512.0f : 256.0f);
                } else {
                    TextGlyphBlitWithShadow(glyph, image, x, width, wide ? 512.0f : 256.0f);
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

/* Unpacks a character's 24 rows of 24 bits to a byte per pixel. The narrow ones
 * (0x20 to 0xEF) are cut to their columns, with three empty ones before.
 * Returns the width. */
s32 TextGlyphDecode(u16 code, u8 *out) {
    u8 *glyph = btlFontData;
    s32 width = 24;
    s32 left;
    s32 y;
    s32 i;
    u8 bits;

    if (code >= 0x20 && code < 0xF0) {
        s32 index = code - 0x20;
        GlyphSpan *span = &btlFontSpans[index];

        left = span->left;
        width = span->width;
        glyph += index * 72;
        for (y = 24; y > 0; y--) {
            for (i = 3; i > 0; i--) {
                *out++ = 0;
            }
            if (left >= 16) {
                glyph += 2;
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            } else if (left >= 8) {
                glyph++;
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 16; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            } else {
                bits = *glyph;
                bits <<= left;
                i = left;
                for (; i < left + width && i < 8; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 16; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
                bits = *glyph;
                for (; i < left + width && i < 24; i++) {
                    BIT(out, bits);
                    bits <<= 1;
                }
                glyph++;
            }
        }
        width += 3;
    } else {
        s32 y;

        if (code >= 0xF000) {
            glyph += ((((code & 0xFF00) - 0xF000) >> 8) * 0xD0 + (code & 0xFF) + 0xB0) * 72;
        } else {
            glyph += 0x288;
        }
        for (y = 24; y > 0; y--) {
            u8 bits;

            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
            bits = *glyph;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            bits <<= 1;
            BIT(out, bits);
            glyph++;
        }
    }
    return width;
}

s32 TextGlyphTextureLoad(u16 text, void *tex, s32 width) {
    void *image;
    void *buffer;
    s32 len;
    s32 size;
    Surface00117270 surface;
    image = (*(void *(**)(s32))memAllocSlot)(0x800);
    UtilFillWords(image, 0x200, 0);
    buffer = (*(void *(**)(s32))memAllocSlot)(0x240);
    len = TextGlyphDecode(text, buffer);
    TextGlyphBlitPlain(buffer, image, 0, len, 32.0f);
    size = len + 1;
    (*(s32 (**)(void *))memFreeSlot)(buffer);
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
    ((s32 (*)(void *, void *, s32, Surface00117270 *)) *(s32 *)njReLoadRectangleTexturePartNumSlot)(tex, image, 0x40000000, &surface);
    memFree(image);
    return size;
}
