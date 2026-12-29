/*
 * Drawing through the main program's Ninja functions, and the field menu's
 * wrappers that scale 640x480 coordinates to the screen. Ninja layouts as in
 * Sega's SDK; the names of the scale table and its fields are inferred.
 */
#ifndef FIELD_DRAW_H
#define FIELD_DRAW_H

#include "common.h"
#include "slots.h"
#include "ninja.h"

/* njSetTextureName attributes of the menu's text textures */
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
