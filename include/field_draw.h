/*
 * Drawing through the main program's Ninja functions, and the field menu's
 * wrappers that scale 640x480 coordinates to the screen. Ninja layouts as in
 * Sega's SDK; the names of the scale table and its fields are inferred.
 */
#ifndef FIELD_DRAW_H
#define FIELD_DRAW_H

#include "common.h"
#include "slots.h"

typedef struct {
    f32 x, y, z;
} NJS_POINT3;

typedef struct {
    f32 x, y;
} NJS_POINT2;

typedef struct NJS_TEXLIST NJS_TEXLIST;

typedef struct {
    s16 sx, sy;
    s16 cx, cy;
    s16 u1, v1;
    s16 u2, v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;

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

/* njSetTextureName attributes, and the menu's global texture numbers */
#define NJD_TEXATTR_GLOBALINDEX 0x00800000
#define NJD_TEXATTR_TYPE_MEMORY 0x40000000
#define TEXATTR_MEMORY (NJD_TEXATTR_TYPE_MEMORY | NJD_TEXATTR_GLOBALINDEX)

/* the texel format of the menu's text textures */
#define MENU_TEXFMT 0x8902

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
extern const ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

/* a window of the field menu, drawn by MenuDrawWindow */
typedef struct {
    s32 state; /* 0 closed, 1 opening, 2 closing, 3 held */
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;

/* a window that slides into place */
typedef struct {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;


/* Ninja's NJS_SCREEN */
typedef struct {
    f32 dist;
    f32 w, h;
    f32 cx, cy;
} NJS_SCREEN;

void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);

#endif
