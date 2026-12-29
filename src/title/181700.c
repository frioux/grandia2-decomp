#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef struct  {
    Point *points;
} Shape181700;
typedef struct {
    f32 x;
    f32 top;
    f32 bottom;
    u8 unkC[8];
} Scale; /* the scale fields of titleScreenScale's entries */
extern Scale D_0018CFB0[];
extern s32 titleScreenScaleIndex;

#define DrawTriangles ((s32 (*)(Shape181700 *, s32, f32, u32))*(s32 *)njDrawTriangle2DSlot)

/* draws a strip of two triangles, scaled for the screen mode and moved by dx;
   with a shadow it is drawn three times more, a pixel to each side */
void DrawTriangle2DOutlineScaled(Shape181700 *shape, s32 shadow, f32 pri, f32 dx) {
    Point points[4];
    Point *old = shape->points;
    f32 sx = D_0018CFB0[titleScreenScaleIndex].x;
    f32 sy = D_0018CFB0[titleScreenScaleIndex].top;
    s32 i;
    Point *d;
    Point *s;

    for (i = 0, s = old, d = points; i < 4; i++, d++, s++) {
        d->x = s->x * sx;
        d->y = s->y * sy;
    }
    shape->points = points;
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
    shape->points = old;
}
