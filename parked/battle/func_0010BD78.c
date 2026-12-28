/* Parked: score 1921. The table and the glyph pointers land in other registers and one is hoisted. */
#include "common.h"

typedef struct {
    f32 x, y, z, w;
} Spot0010BD78;

typedef struct {
    f32 x, y;               /* +0x0 */
    f32 u;                  /* +0x8 */
    f32 v;                  /* +0xC */
    Spot0010BD78 uv;        /* +0x10 */
} Sprite0010BD78;

typedef struct {
    f32 left;
    f32 top;
    f32 advance;            /* +0x8 */
    f32 pad;
    Spot0010BD78 uv;        /* +0x10 */
} Glyph0010BD78;

typedef struct {
    Glyph0010BD78 glyph[10];
    Glyph0010BD78 minus;    /* +0x140 */
} Font0010BD78;

typedef struct {
    s32 v[8];
} Table0010BD78;

extern Table0010BD78 D_00166318;
extern s32 func_0010BAF0(s32, s32 *);

/* Draws a number with its digits from `font`, at least `digits` wide. */
void func_0010BD78(s32 value, s32 digits, Sprite0010BD78 *sprite, Font0010BD78 *font, f32 alpha) {
    Table0010BD78 work;
    s32 negative;
    s32 first;
    s32 i;
    Glyph0010BD78 *glyph;

    sprite->v = sprite->y + font->glyph[0].top;
    if (digits < 0) {
        negative = 1;
        digits = -digits;
    } else {
        negative = 0;
    }
    work = D_00166318;
    if (value >= work.v[digits - 1]) {
        sprite->uv = font->minus.uv;
        if (negative) {
            sprite->x -= digits * font->minus.advance;
        }
        for (i = digits; i > 0; i--) {
            sprite->u = sprite->x + font->minus.left;
            ((void (*)(Sprite0010BD78 *, f32)) *(s32 *)0x100600)(sprite, alpha);
            sprite->x += font->minus.advance;
        }
    } else if (value <= 0) {
        sprite->uv = font->glyph[0].uv;
        if (negative) {
            sprite->x -= font->glyph[0].advance;
        }
        sprite->u = sprite->x + font->glyph[0].left;
        ((void (*)(Sprite0010BD78 *, f32)) *(s32 *)0x100600)(sprite, alpha);
        sprite->x += font->glyph[0].advance;
    } else {
        first = func_0010BAF0(value, work.v);
        if (negative) {
            for (i = first; i < 8; i++) {
                glyph = &font->glyph[work.v[i]];
                sprite->x -= glyph->advance;
            }
        }
        for (i = first; i < 8; i++) {
            sprite->uv = font->glyph[work.v[i]].uv;
            sprite->u = sprite->x + font->glyph[work.v[i]].left;
            ((void (*)(Sprite0010BD78 *, f32)) *(s32 *)0x100600)(sprite, alpha);
            sprite->x += font->glyph[work.v[i]].advance;
        }
    }
}
