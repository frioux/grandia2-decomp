/* Numbers drawn with the menu's digit sprites. */
#include "common.h"
#include "field_draw.h"

/* how DrawNumberEx draws */
typedef struct {
    s32 value;
    s32 width;
    s32 kind;   /* 0: right aligned, 1: left aligned, 2: with leading zeros */
    f32 pri;
    u32 row;    /* the colour: a row of the digit texture */
    s32 second; /* 1: the other digit sheet, 2: the menu's own digits */
    s32 sign;   /* 1, 2: a mark after the number; 3: before it */
} NumberStyle;

extern s32 FldIntToDigits();
extern s32 FldIntToDigitsN();
extern void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern const NJS_TEXANIM gMenuNumberFirstAnimInit;
extern const NJS_TEXANIM gMenuNumberOtherAnimInit;
extern struct NJS_TEXLIST gMenuNumberTexList;
extern struct NJS_TEXLIST titleCardTexList;
extern NJS_TEXANIM gMenuDigitAnim;

/* the four digits of a number below 10000; returns where the first is */
s32 SplitDigits(s32 value, u8 *digits) {
    s32 three;
    s32 small;
    s32 rest = value;

    digits[3] = 0;
    digits[2] = 0;
    digits[1] = 0;
    digits[0] = 0;
    if (value >= 1000) {
        do {
            digits[0]++;
            rest -= 1000;
        } while (rest >= 1000);
    }
    while (rest >= 100) {
        digits[1]++;
        rest -= 100;
    }
    while (rest >= 10) {
        digits[2]++;
        rest -= 10;
    }
    digits[3] = rest;
    if (value >= 1000) {
        return 0;
    }
    if (value >= 100) {
        return 1;
    }
    small = value < 10;
    three = 3;
    if (small) {
        return three;
    }
    return 2;
}

/* draws a number at the sprite, which it moves past it */
void DrawNumber(s32 value, NJS_SPRITE *pos, s32 kind, u8 width, f32 z) {
    u8 digits[16];
    s32 n;
    s32 pad;
    s32 i;
    u8 *p = digits;

    switch (kind) {
    case 0:
        n = FldIntToDigits(value, p, width);
        break;
    case 1:
    case 2:
        n = FldIntToDigitsN(value, p, width);
        break;
    }
    pad = width - n;
    if (kind == 2) {
        for (i = 0; i < pad; i++) {
            DrawSprite2D(pos, 0, z, 0x22);
            pos->p.x += 12.0f;
        }
    } else {
        pos->p.x += pad * 12.0f;
    }
    if (pad < width) {
        pad = width - pad;
        do {
            DrawSprite2D(pos, *p, z, 0x22);
            pad--;
            p++;
            pos->p.x += 12.0f;
        } while (pad != 0);
    }
}

void DrawNumberEx(NJS_SPRITE *sprite, NumberStyle *item) {
    u8 digits[16];
    NJS_SPRITE copy;
    NJS_TEXLIST *oldList;
    NJS_TEXANIM *oldAnim;
    NJS_TEXANIM first;
    NJS_TEXANIM other;
    s32 i;
    s32 j;
    s32 n;
    u8 *p;
    oldList = sprite->tlist;
    oldAnim = sprite->tanim;
   first = gMenuNumberFirstAnimInit;
    sprite->tlist = &gMenuNumberTexList;
    other = gMenuNumberOtherAnimInit;
    for (i = 0; i < 2; i++) {
        if (i != 0) {
            sprite->tanim = &other;
        } else {
            sprite->tanim = &first;
        }
        switch (item->row) {
            case 0:
                break;
            case 1:
                sprite->tanim->v1 += 0x30;
                sprite->tanim->v2 += 0x30;
                break;
            case 2:
                sprite->tanim->v1 += 0x60;
                sprite->tanim->v2 += 0x60;
                break;
            case 3:
                sprite->tanim->v1 += 0x90;
                sprite->tanim->v2 += 0x90;
                break;
            case 4:
                sprite->tanim->v1 += 0xC0;
                sprite->tanim->v2 += 0xC0;
                break;
        }
    }
    if (item->sign == 3) {
        sprite->tanim = &other;
        sprite->tanim->u1 = 0xB4;
        sprite->tanim->u2 = 0xC0;
        sprite->p.y += 8.0f;
        DrawSprite2D(sprite, 0, item->pri, 0x22);
        sprite->p.x += 12.0f;
        sprite->p.y -= 8.0f;
    }
    if (item->second != 0) {
        sprite->tanim = &other;
    } else {
        sprite->tanim = &first;
    }
    p = digits;
    switch (item->kind) {
        case 0:
            n = FldIntToDigits(item->value, p, item->width);
            break;
        case 1:
        case 2:
            n = FldIntToDigitsN(item->value, p, item->width);
            break;
    }
    i = item->width - n;
    if (item->kind == 2) {
        for (j = 0; j < i; j++) {
            DrawSprite2D(sprite, 0, item->pri, 0x22);
            sprite->p.x += 12.0f;
        }
    } else {
        sprite->p.x += i * 12.0f;
    }
    for (; i < item->width; i++) {
        sprite->tanim->u1 = (*p) * 12;
        sprite->tanim->u2 = ((*p) * 12) + 12;
        if (item->second == 2) {
            copy.p.x = sprite->p.x;
            copy.p.y = sprite->p.y;
            copy.tlist = &titleCardTexList;
            copy.tanim = &gMenuDigitAnim;
            copy.ang = 0;
            copy.sx = 1.0f;
            copy.sy = 1.0f;
            copy.p.z = 0.0f;
            DrawSprite2D(&copy, *p, item->pri, 0x22);
        } else {
            DrawSprite2D(sprite, 0, item->pri, 0x22);
        }
        p++;
        sprite->p.x += 12.0f;
    }
    if (item->sign == 1) {
        sprite->tanim->u1 = 0x78;
        sprite->tanim->u2 = 0x84;
        DrawSprite2D(sprite, 0, item->pri, 0x22);
        sprite->p.x += 12.0f;
    } else
        if (item->sign == 2) {
        sprite->tanim->u1 = 0x84;
        sprite->tanim->u2 = 0x90;
        DrawSprite2D(sprite, 0, item->pri, 0x22);
        sprite->p.x += 12.0f;
    }
    sprite->tlist = oldList;
    sprite->tanim = oldAnim;
}
