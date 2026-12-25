/*
 * Drawing through the main program's Ninja functions, and the field menu's
 * wrappers that scale 640x480 coordinates to the screen. Ninja layouts as in
 * Sega's SDK; the names of the scale table and its fields are inferred.
 */
#ifndef FIELD_DRAW_H
#define FIELD_DRAW_H

#include "common.h"

typedef struct {
    f32 x, y, z;
} NJS_POINT3;

typedef struct {
    f32 x, y;
} NJS_POINT2;

typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct NJS_TEXANIM NJS_TEXANIM;

typedef struct {
    NJS_POINT3 p;
    f32 sx, sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;

typedef struct {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;

/* njDrawSprite2D attributes used by the menu */
#define MENU_SPRITE_ATTR 0x22
#define MENU_SPRITE_PRI (-16.0f)

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;

/* one per display setting, chosen by gScreenScaleIndex */
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

#define njDrawSprite2D (*(void (**)(NJS_SPRITE *, s32, f32, u32))0x100614)

void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);

#endif
