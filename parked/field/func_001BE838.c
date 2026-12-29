/* Score 360: registers of the hoisted loads before the loop. */
#include "common.h"
#include "field_draw.h"

/* a number to draw with the menu's digit sprites */
typedef struct {
    s32 value;
    s32 digits;
    s32 padding; /* 0: none; 1: blank; 2: zeros */
    f32 pri;
    s32 color;
    s32 wide; /* 1: the second set of digits; 2: the icon set */
    s32 suffix;
} Number;

extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM D_00242300;
extern NJS_TEXANIM D_00242318;
extern s32 FldIntToDigits(s32 value, u8 *out, s32 length);
extern s32 FldIntToDigitsN(s32 value, u8 *out, s32 length);

/* draws a number at the sprite's position, moving it past the digits */
void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number) {
    u8 digits[16];
    NJS_SPRITE copy;
    NJS_TEXANIM thin;
    NJS_TEXANIM wide;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
    s32 i;
    s32 length;
    u8 *d;
    s32 suffix;

    tlist = sprite->tlist;
    tanim = sprite->tanim;
    thin = D_00242300;
    wide = D_00242318;
    suffix = number->suffix;
    sprite->tlist = &gMsgTexList;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            sprite->tanim = &thin;
        } else {
            sprite->tanim = &wide;
        }
        switch ((u32)number->color) {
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
    if (suffix == 3) {
        sprite->tanim = &wide;
        sprite->tanim->u1 = 0xB4;
        sprite->tanim->u2 = 0xC0;
        sprite->p.y += 8.0f;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
        sprite->p.y -= 8.0f;
    }
    if (number->wide == 0) {
        sprite->tanim = &thin;
    } else {
        sprite->tanim = &wide;
    }
    d = digits;
    switch (number->padding) {
    case 0:
        length = FldIntToDigits(number->value, d, number->digits);
        break;
    case 1:
    case 2:
        length = FldIntToDigitsN(number->value, d, number->digits);
        break;
    }
    i = number->digits - length;
    if (number->padding == 2) {
        s32 n;

        if (i > 0) {
            n = i;
            do {
                DrawSprite2D(sprite, 0, number->pri, 0x22);
                sprite->p.x += 12.0f;
            } while (--n != 0);
        }
    } else {
        sprite->p.x += i * 12.0f;
    }
    for (; i < number->digits; i++, d++) {
        sprite->tanim->u1 = *d * 12;
        sprite->tanim->u2 = *d * 12 + 12;
        if (number->wide == 2) {
            copy.p.x = sprite->p.x;
            copy.p.y = sprite->p.y;
            copy.tlist = &gMenuTexList;
            copy.tanim = gMenuDigitAnim;
            copy.ang = 0;
            copy.sx = 1.0f;
            copy.sy = 1.0f;
            copy.p.z = 0.0f;
            DrawSprite2D(&copy, *d, number->pri, 0x22);
        } else {
            DrawSprite2D(sprite, 0, number->pri, 0x22);
        }
        sprite->p.x += 12.0f;
    }
    if (number->suffix == 1) {
        sprite->tanim->u1 = 0x78;
        sprite->tanim->u2 = 0x84;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
    } else if (number->suffix == 2) {
        sprite->tanim->u1 = 0x84;
        sprite->tanim->u2 = 0x90;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
    }
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}
