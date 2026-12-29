/*
 * The 2D drawing calls with 640x480 coordinates scaled to the display mode
 * (titleScreenScale). "SpriteY" variants use the sprites' vertical scale.
 */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

/* njDrawScroll's argument as words; only the coordinates are touched */
typedef struct {
    f32 v[29];
} ScrollWords;

/* D_0018CFB0 is &titleScreenScale[0].x */
typedef struct {
    f32 x;
    f32 y;
    f32 spriteY;
    u8 unkC[8];
} ScaleFactors;

extern ScreenScale titleScreenScale[];
extern s32 titleScreenScaleIndex;
extern ScaleFactors D_0018CFB0[];

/* matching quirk: two functions match only with the table read as constant */
extern const ScreenScale kScale[] asm("titleScreenScale");

void DrawScrollScaled(ScrollWords *src) {
    ScrollWords prim = *src;
    prim.v[11] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[13] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[5] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[16] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[12] *= titleScreenScale[titleScreenScaleIndex].y;
    prim.v[14] *= titleScreenScale[titleScreenScaleIndex].y;
    prim.v[6] *= titleScreenScale[titleScreenScaleIndex].y;
    prim.v[17] *= titleScreenScale[titleScreenScaleIndex].y;
    (*(void (**)(ScrollWords *))njDrawScrollSlot)(&prim);
}

void DrawScrollScaledSpriteY(ScrollWords *src) {
    ScrollWords prim = *src;
    prim.v[11] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[13] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[5] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[16] *= titleScreenScale[titleScreenScaleIndex].x;
    prim.v[12] *= titleScreenScale[titleScreenScaleIndex].spriteY;
    prim.v[14] *= titleScreenScale[titleScreenScaleIndex].spriteY;
    prim.v[6] *= titleScreenScale[titleScreenScaleIndex].spriteY;
    prim.v[17] *= titleScreenScale[titleScreenScaleIndex].spriteY;
    (*(void (**)(ScrollWords *))njDrawScrollSlot)(&prim);
}

void DrawTriangle2DScaled(NJS_POINT2COL *shape, s32 arg1, s32 arg2) {
    NJS_POINT2 *point = shape->p;
    u32 i;

    for (i = 0; i < shape->num; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].y;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(NJS_POINT2COL *, s32, s32))njDrawTriangle2DSlot)(shape, arg1, arg2);
}

void DrawTriangle2DScaledSpriteY(NJS_POINT2COL *shape, s32 arg1, s32 arg2) {
    NJS_POINT2 *point = shape->p;
    u32 i;

    for (i = 0; i < shape->num; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].spriteY;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(NJS_POINT2COL *, s32, s32))njDrawTriangle2DSlot)(shape, arg1, arg2);
}

/* draws a strip of two triangles, scaled for the screen mode and moved by dx;
   with a shadow it is drawn three times more, a pixel to each side */
#define DrawTriangles ((s32 (*)(NJS_POINT2COL *, s32, f32, u32))*(s32 *)njDrawTriangle2DSlot)

/* draws a strip of two triangles, scaled for the screen mode and moved by dx;
   with a shadow it is drawn three times more, a pixel to each side */
void DrawTriangle2DOutlineScaled(NJS_POINT2COL *shape, s32 shadow, f32 pri, f32 dx) {
    NJS_POINT2 points[4];
    NJS_POINT2 *old = shape->p;
    f32 sx = D_0018CFB0[titleScreenScaleIndex].x;
    f32 sy = D_0018CFB0[titleScreenScaleIndex].y;
    s32 i;
    NJS_POINT2 *d;
    NJS_POINT2 *s;

    for (i = 0, s = old, d = points; i < 4; i++, d++, s++) {
        d->x = s->x * sx;
        d->y = s->y * sy;
    }
    shape->p = points;
    for (i = 0, d = points; i < 2; i++, d++) {
        d->x += dx;
    }
    DrawTriangles(shape, 2, pri, 0x80000062);
    if (shadow) {
        for (i = 0, d = points; i < 4; i++, d++) {
            d->x += 1.0f;
        }
        DrawTriangles(shape, 2, pri, 0x80000062);
        for (i = 0, d = points; i < 4; i++, d++) {
            d->y += 1.0f;
        }
        DrawTriangles(shape, 2, pri, 0x80000062);
        for (i = 0, d = points; i < 4; i++, d++) {
            d->x -= 1.0f;
        }
        DrawTriangles(shape, 2, pri, 0x80000062);
    }
    shape->p = old;
}

void DrawPolygon2DScaled(NJS_POINT2COL *shape, s32 arg1, s32 arg2) {
    NJS_POINT2 *point = shape->p;
    u32 i;

    for (i = 0; i < shape->num; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].y;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(NJS_POINT2COL *, s32, s32))njDrawPolygon2DSlot)(shape, arg1, arg2);
}

void DrawPolygon2DScaledSpriteY(NJS_POINT2COL *shape, s32 arg1, s32 arg2) {
    NJS_POINT2 *point = shape->p;
    u32 i;

    for (i = 0; i < shape->num; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].spriteY;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(NJS_POINT2COL *, s32, s32))njDrawPolygon2DSlot)(shape, arg1, arg2);
}

/* njDrawSprite2D through a copy, so the caller's sprite is left alone */
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    njDrawSprite2D(&copy, n, pri, attr);
}

void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    copy.p.x *= kScale[titleScreenScaleIndex].x;
    copy.sx *= kScale[titleScreenScaleIndex].x;
    copy.p.y *= kScale[titleScreenScaleIndex].spriteY;
    copy.sy *= kScale[titleScreenScaleIndex].spriteY;
    njDrawSprite2D(&copy, n, pri, attr);
}

/* projects a 3D point and takes the screen scale out of the result */
void ScreenUnscalePoint(void *src, void *dest, NJS_POINT2 *point) {
    (*(void (**)(void))njProjectScreenSlot)();
    {
        f32 x = point->x;
        f32 y = point->y;

        x /= titleScreenScale[titleScreenScaleIndex].x;
        y /= titleScreenScale[titleScreenScaleIndex].spriteY;
        point->x = x;
        point->y = y;
    }
}

typedef struct {
    u8 unk0[4];
    NJS_POINT2 min;
    NJS_POINT2 max;
} Box;

void SetScreenScaled(Box *box) {
    box->min.x *= kScale[titleScreenScaleIndex].x;
    box->max.x *= kScale[titleScreenScaleIndex].x;
    box->min.y *= kScale[titleScreenScaleIndex].y;
    box->max.y *= kScale[titleScreenScaleIndex].y;
    (*(void (**)(Box *))njSetScreenSlot)(box);
}
