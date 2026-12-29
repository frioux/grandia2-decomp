/* Drawing in the battle: sprites (src/battle/btl_sprite.c) and the wrappers of
 * Ninja's functions (btl_draw.c). */
#ifndef BTL_DRAW_H
#define BTL_DRAW_H

#include "common.h"
#include "ninja.h"

/* SpriteStyle.flags */
#define SPRITE_FLIP_X 1
#define SPRITE_FLIP_Y 2
#define SPRITE_DEPTH 4      /* 3D: the depth is given, not the distance's */
#define SPRITE_SIZE 8       /* 3D: the same size from any distance */
#define SPRITE_ASPECT 0x10  /* 3D: corrected for the shape of the pixels */

/* pixels are higher than wide */
#define PIXEL_ASPECT 0.91f

/* How a sprite is drawn */
typedef struct {
    f32 scaleX, scaleY;
    s32 angle;              /* +0x8 */
    u32 flags;              /* +0xC: SPRITE_... */
    s32 color;              /* +0x10: these two for a strip only */
    s32 specular;
} SpriteStyle;

/* One picture of a sprite sheet */
typedef struct {
    f32 width, height;
    f32 originX, originY;   /* +0x8 */
    f32 u0, v0, u1, v1;     /* +0x10 */
} SpriteFrame;

/* Ninja's sprite */
typedef struct {
    NJS_VECTOR p;
    f32 sx, sy;             /* +0xC */
    s32 ang;
    void *tlist;            /* +0x18 */
    const void *tanim;
} BtlSprite;

/* A corner of a triangle in the world or on the screen, as Ninja draws them */
typedef struct {
    f32 x, y, z;
    f32 u, v;               /* +0xC */
    s32 color;              /* +0x14 */
    s32 specular;
} BtlVertex;

extern void BtlSpriteDraw(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z);
extern void BtlSpriteDrawStrip(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z);
extern void BtlSpriteDraw3d(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth);
extern void BtlSpriteDraw3dStrip(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth);
extern void UtilWorldToScreen(s32 matrix, NJS_VECTOR *point, f32 *out);

#endif
