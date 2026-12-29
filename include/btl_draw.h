/* Drawing in the battle: sprites (src/battle/btl_sprite.c) and the wrappers of
 * Ninja's functions (btl_draw.c). */
#ifndef BTL_DRAW_H
#define BTL_DRAW_H

#include "common.h"
#include "ninja.h"

typedef struct {
    f32 x, y;
} NJS_POINT2;

/* coloured points on the screen; tex counts in pixels of the texture */
typedef struct {
    NJS_POINT2 *p;
    NJS_COLOR *col;
    NJS_COLOR *tex;
    s32 num;
} NJS_POINT2COL;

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
    u32 color;              /* +0x10: these two for a strip only */
    s32 specular;
} SpriteStyle;

/* One picture of a sprite sheet */
typedef struct {
    f32 width, height;
    f32 originX, originY;   /* +0x8 */
    f32 u0, v0, u1, v1;     /* +0x10 */
} SpriteFrame;

/* A rectangle on the screen and in the texture, as njDrawQuadTexture takes it */
typedef struct {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;     /* +0x10 */
} ScreenQuad;

/* Ninja's screen: how far it is from the eye, its size and middle */
typedef struct {
    f32 dist;
    f32 w, h;
    f32 cx, cy;
} NJS_SCREEN;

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

/* what njDrawPolygon and njDrawTexture take */
typedef struct {
    f32 x, y, z;
    u32 color;
} BtlColorVertex;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} BtlTexVertex;

/* a texture as it is before it is loaded (NJS_TEXINFO) */
typedef struct {
    void *file;
    s32 unk4[10];
} TextureInfo;

/* A texture in Ninja's memory */
typedef struct {
    u8 unk0[0xC];
    u32 width;
    u32 height;
    u8 unk14[0x14];
} TextureImage;

typedef struct {
    s32 id;
    s32 unk4;
    u8 unk8[8];
    s32 unk10;
    s32 unk14;
    TextureImage image;     /* +0x18 */
    u16 users;              /* +0x40: 0 free */
} LoadedTexture;

/* the library's variables, which the main executable's table points to */
#define LOADED_TEXTURES (**(LoadedTexture ***)0x1020BC)
#define LOADED_TEXTURE_COUNT (**(u32 **)0x1020C0)
#define NO_TEXTURE 0x1000

#define SCREEN_POINT(points, i, px, py) \
    (points)[i].x = (px); \
    (points)[i].y = (py)
#define SCREEN_TEX(texs, i, tu, tv) \
    (texs)[i].tex.u = (tu); \
    (texs)[i].tex.v = (tv)

/* Lists of points: each with a colour, and in the "key lists" with a place in
 * the texture. The 12 ones are for points in the world. */
extern void Point2ColAlloc(NJS_POINT2COL *list, s32 num);
extern void Point2ColFree(NJS_POINT2COL *list);
extern void Point2ColTexAlloc(NJS_POINT2COL *list, s32 num);
extern void Point2ColTexFree(NJS_POINT2COL *list);
extern void Point3ColAlloc(NJS_POINT3COL *list, s32 num);
extern void Point3ColFree(NJS_POINT3COL *list);
extern void Point3ColTexAlloc(NJS_POINT3COL *list, s32 num);
extern void Point3ColTexFree(NJS_POINT3COL *list);
extern void BtlDrawTriangle2D(NJS_POINT2COL *list, s32 num, f32 z, u32 mode);

extern void BtlSetScreen(NJS_SCREEN *screen);
extern void BtlDrawSprite2D(BtlSprite *sprite, s32 n, f32 z, u32 mode);

extern void BtlSpriteDraw(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z);
extern void BtlSpriteDrawStrip(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z);
extern void BtlSpriteDraw3d(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth);
extern void BtlSpriteDraw3dStrip(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth);
extern void UtilWorldToScreen(s32 matrix, NJS_VECTOR *point, f32 *out);

/* the alpha part of a colour, from a value up to 0xFF000000 */
#define ALPHA(value) ((u32)(value) & 0xFF000000)

#endif
