/* Drawing a number with digit sprites. */
#include "common.h"
#include "slots.h"

#define DRAW(s, a) ((void (*)(GlyphSprite *, f32))*(s32 *)njDrawQuadTextureSlot)(s, a)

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

/* Splits a number into its eight decimal digits and returns how many of the
 * leading ones are zero. */
s32 UtilSplitDigits(s32 value, s32 *digits) {
    s32 rest = value;

    digits[0] = digits[1] = digits[2] = digits[3] = digits[4] = digits[5] = digits[6] = digits[7] = 0;
    while (rest > 9999999) {
        rest -= 10000000;
        (*digits)++;
    }
    digits++;
    while (rest > 999999) {
        rest -= 1000000;
        (*digits)++;
    }
    digits++;
    while (rest > 99999) {
        rest -= 100000;
        (*digits)++;
    }
    digits++;
    while (rest >= 10000) {
        rest -= 10000;
        (*digits)++;
    }
    digits++;
    while (rest >= 1000) {
        rest -= 1000;
        (*digits)++;
    }
    digits++;
    while (rest >= 100) {
        rest -= 100;
        (*digits)++;
    }
    digits++;
    while (rest >= 10) {
        rest -= 10;
        (*digits)++;
    }
    digits++;
    *digits = rest;
    if (value > 9999999) {
        return 0;
    }
    if (value > 999999) {
        return 1;
    }
    if (value > 99999) {
        return 2;
    }
    if (value >= 10000) {
        return 3;
    }
    if (value >= 1000) {
        return 4;
    }
    if (value >= 100) {
        return 5;
    }
    return value >= 10 ? 6 : 7;
}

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
