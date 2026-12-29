/* Text on the screen: clearing the textures that lines are drawn into, drawing
 * a quad four times for an outline, measuring lines. */
#include "common.h"
#include "slots.h"
#include "btl_text.h"

typedef struct {
    f32 x0, y0;
    f32 x1, y1;
} TextQuad;

void BtlTextClear(s32 texture, s32 flags) {
    void *image;
    s32 wide = flags & TEXT_WIDE;
    TextureRect rect;

    if (wide) {
        image = (void *)memAlloc(0x8000);
        UtilFillWords(image, 0x2000, 0);
    } else {
        image = (void *)memAlloc(0x4000);
        UtilFillWords(image, 0x1000, 0);
    }
    if (wide) {
        rect.width = 512;
        rect.stride = 512;
    } else {
        rect.width = 256;
        rect.stride = 256;
    }
    rect.unk8 = 0;
    rect.height = 32;
    rect.unkC = 0;
    rect.unk10 = 0;
    rect.unk14 = 0;
    njReLoadRectangleTexturePartNum(texture, image, 0x40000000, &rect);
    memFree(image);
}

/* Draws a quad, and with flag 1 three more, each a pixel off the last. */
void BtlDrawQuadTextureOutlined(TextQuad *quad, s32 flags, f32 z) {
    njDrawQuadTexture(quad, z);
    if (flags & 1) {
        quad->x0 += 1.0f;
        quad->x1 += 1.0f;
        njDrawQuadTexture(quad, z);
        quad->y0 += 1.0f;
        quad->y1 += 1.0f;
        njDrawQuadTexture(quad, z);
        quad->x0 -= 1.0f;
        quad->x1 -= 1.0f;
        njDrawQuadTexture(quad, z);
        quad->y0 -= 1.0f;
        quad->y1 -= 1.0f;
    }
}

/* The same for a quad given by a corner and two edges. */
void BtlDrawSpriteTurnedOutlined(NJS_POINT2 *quad, s32 flags) {
    njDrawQuadTextureEx(quad);
    if (flags & 1) {
        quad->x += 1.0f;
        njDrawQuadTextureEx(quad);
        quad->y += 1.0f;
        njDrawQuadTextureEx(quad);
        quad->x -= 1.0f;
        njDrawQuadTextureEx(quad);
        quad->y -= 1.0f;
    }
}

/* Width of a line of text, without the spaces it starts with. */
s32 TextWidth(u8 *text, s32 length) {
    s32 width = 0;
    s32 glyph;

    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        text++;
        length--;
    }
    for (; length > 0; length--, text++) {
        if (*text != 0) {
            if (length >= 2 && text[1] >= 0xF0) {
                text++;
                length--;
                width += 24;
            } else {
                glyph = (*text - ' ') * 2 + 1;
                width += ((u8 *)btlFontSpans)[glyph] + 3;
            }
        }
    }
    return text[-1] >= 0xF0 ? width : width + 3;
}

/* Length of the first line of text that is at most `limit` wide. */
s32 TextLineFit(u8 *text, s32 length, s32 limit) {
    s32 count = 0;
    s32 width = 0;
    s32 fit;
    u8 *widths;
    s32 raw;
    s16 c;
    s32 glyph;

    while (length > 0 && (*text == 0 || (*text == ' ' && text[1] < 0xF0))) {
        text++;
        length--;
        count++;
    }
    fit = count;
    if (length > 0) {
        widths = (u8 *)btlFontSpans;
        do {
            if (*text != 0) {
                if (length >= 2 && text[1] >= 0xF0) {
                    width += 24;
                    text++;
                    length--;
                    count++;
                } else {
                    raw = *text;
                    glyph = (raw - ' ') * 2 + 1;
                    c = raw;
                    if (c == ' ') {
                        fit = count;
                    }
                    width += widths[glyph] + 3;
                    if (c == '|') {
                        fit = count + 1;
                        break;
                    }
                    if (width >= limit) {
                        break;
                    }
                    if (c == '/') {
                        fit = count + 1;
                    }
                    if (c == '-' && length >= 2 && (u32)(text[1] - '0') >= 10) {
                        fit = count + 1;
                    }
                }
            }
            if (width >= limit) {
                break;
            }
            text++;
            length--;
            count++;
        } while (length > 0);
    }
    return length <= 0 ? count : fit;
}
