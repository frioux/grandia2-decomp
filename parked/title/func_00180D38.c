// Parked: score 1417. The two saved sprite pointers get the other's register and stack slot.
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    s32 value;
    s32 width;
    s32 kind;
    f32 pri;
    u32 row;
    s32 second;
    s32 sign;
} Counter180D38;
extern s32 FldIntToDigits();
extern s32 FldIntToDigitsN();
extern void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern NJS_TEXANIM D_0018CF60;
extern NJS_TEXANIM D_0018CF78;
extern NJS_TEXLIST D_00187C38;
extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXANIM gMenuDigitAnim;

void DrawNumberEx(NJS_SPRITE *sprite, Counter180D38 *item) {
    u8 digits[16];
    NJS_SPRITE copy;
    NJS_TEXLIST *oldList;
    NJS_TEXANIM *oldAnim;
    NJS_TEXANIM first;
    NJS_TEXANIM other;
    s32 i;
    s32 n;
    u8 *p;
    oldList = sprite->tlist;
    oldAnim = sprite->tanim;
    sprite->tlist = &D_00187C38;
    first = D_0018CF60;
    other = D_0018CF78;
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
        NJS_TEXANIM *t = &other;
        t->u2 = 0xC0;
        t->u1 = 0xB4;
        sprite->tanim = t;
        sprite->p.y += 8.0f;
        DrawSprite2D(sprite, 0, item->pri, 0x22);
        sprite->p.y -= 8.0f;
        sprite->p.x += 12.0f;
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
        for (n = i; n > 0; n--) {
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
            copy.p.z = 0.0f;
            copy.sx = 1.0f;
            copy.sy = 1.0f;
            copy.ang = 0;
            copy.tlist = &titleCardTexList;
            copy.tanim = &gMenuDigitAnim;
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
    sprite->tanim = oldAnim;
    sprite->tlist = oldList;
}
