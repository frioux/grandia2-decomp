#include "common.h"
#include "slots.h"

typedef struct {
    f32 u0, v0, u1, v1;
} GlyphUv;

typedef struct {
    f32 x, y;
    f32 left, top;
    GlyphUv uv;
} GlyphSprite;

typedef struct {
    f32 left, top;
    f32 advance;
    f32 unkC;
    GlyphUv uv;
} Glyph;

typedef struct {
    s32 v[8];
} DigitTable;

extern DigitTable btlPowersOfTen;
extern s32 UtilSplitDigits(s32, s32 *);

#define DRAW(s, a) ((void (*)(GlyphSprite *, f32))*(s32 *)njDrawQuadTextureSlot)(s, a)

/* Draws a number with a font of ten digits and the mark that stands for one too
 * large; a negative count of digits sets it flush right. */
void BtlDrawNumber(s32 value, s32 digits, GlyphSprite *sprite, Glyph *font, f32 z) {
    s32 right;
    DigitTable work;
    s32 i;
    s32 first;
    s32 n;
    s32 *d;

    sprite->top = sprite->y + font[0].top;
    if (digits < 0) {
        right = 1;
        digits = -digits;
    } else {
        right = 0;
    }
    work = btlPowersOfTen;
    if (value >= work.v[digits - 1]) {
        sprite->uv = font[10].uv;
        if (right) {
            sprite->x -= font[10].advance * digits;
        }
        for (n = digits; n > 0; n--) {
            sprite->left = sprite->x + font[10].left;
            DRAW(sprite, z);
            sprite->x += font[10].advance;
        }
    } else if (value <= 0) {
        sprite->uv = font[0].uv;
        if (right) {
            sprite->x -= font[0].advance;
        }
        sprite->left = sprite->x + font[0].left;
        DRAW(sprite, z);
        sprite->x += font[0].advance;
    } else {
        first = UtilSplitDigits(value, work.v);
        if (right) {
            for (i = first, d = &work.v[first]; i < 8; i++, d++) {
                sprite->x -= font[*d].advance;
            }
        }
        for (d = &work.v[first]; first < 8; first++, d++) {
            sprite->uv = font[*d].uv;
            sprite->left = sprite->x + font[*d].left;
            DRAW(sprite, z);
            sprite->x += font[*d].advance;
        }
    }
}
