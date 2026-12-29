/* Parked: score 1461. The table and the glyph pointers land in other registers and one is hoisted. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Spot0010BD78;
typedef struct  {
    f32 x;
    f32 y;
    f32 u;
    f32 v;
    Spot0010BD78 uv;
} Sprite0010BD78;
typedef struct  {
    f32 left;
    f32 top;
    f32 advance;
    f32 pad;
    Spot0010BD78 uv;
} Glyph0010BD78;
typedef struct  {
    Glyph0010BD78 glyph[10];
    Glyph0010BD78 minus;
} Font0010BD78;
typedef struct  {
    s32 v[8];
} Table0010BD78;
extern Table0010BD78 btlPowersOfTen;
extern s32 UtilSplitDigits(s32, s32 *);

void BtlDrawNumber(s32 value, s32 digits, Sprite0010BD78 *sprite, Font0010BD78 *font, f32 alpha) {
    Table0010BD78 work;
    s32 negative;
    s32 first;
    s32 i;
    s32 i_b;
    sprite->v = sprite->y + font->glyph[0].top;
    if (digits < 0) {
        negative = 1;
        digits = -digits;
    } else {
        negative = 0;
    }
    work = btlPowersOfTen;
    if (value >= work.v[digits - 1]) {
        sprite->uv = font->minus.uv;
        if (negative) {
            sprite->x -= font->minus.advance * digits;
        }
        for (i_b = digits; i_b > 0; i_b--) {
            sprite->u = sprite->x + font->minus.left;
            ((void (*)(Sprite0010BD78 *, f32)) (*((s32 *) 0x100600)))(sprite, alpha);
            sprite->x += font->minus.advance;
        }
    } else
        if (value <= 0) {
        sprite->uv = font->glyph[0].uv;
        if (negative) {
            do {
                sprite->x -= font->glyph[0].advance;
            }
            while (0);
        }
        sprite->u = sprite->x + font->glyph[0].left;
        ((void (*)(Sprite0010BD78 *, f32)) (*((s32 *) 0x100600)))(sprite, alpha);
        sprite->x += font->glyph[0].advance;
    } else {
        first = UtilSplitDigits(value, work.v);
        if (negative) {
            for (i = first; i < 8; i++) {
                do {
                }
                while (0);
                sprite->x -= (&font->glyph[work.v[i]])->advance;
            }
        }
        for (i = first; i < 8; i++) {
            sprite->uv = font->glyph[work.v[i]].uv;
            sprite->u = font->glyph[work.v[i]].left + sprite->x;
            ((void (*)(Sprite0010BD78 *, f32)) (*((s32 *) 0x100600)))(sprite, alpha);
            sprite->x += font->glyph[work.v[i]].advance;
        }
    }
}
