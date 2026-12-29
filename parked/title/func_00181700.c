// Parked: score 105. The loops over the points use another pointer register.
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef struct  {
    Point *points;
} Shape181700;
typedef struct  {
    f32 x;
    f32 y;
    u8 unk8[0xC];
} Scale181700;
extern Scale181700 D_0018CFB0[];
extern s32 titleScreenScaleIndex;

void DrawTriangle2DOutlineScaled(Shape181700 *shape, s32 shadow, f32 pri, f32 dx) {
    Point points[4];
    Point *old = shape->points;
    float new_var;
    f32 sx = D_0018CFB0[titleScreenScaleIndex].x;
    f32 sy = D_0018CFB0[titleScreenScaleIndex].y;
    s32 i;
    {
        Point *d;
        Point *s;
        s = old;
        d = points;
        for (i = 3; i >= 0; i--) {
            new_var = d->x * sx;
            d->x = s->x;
            d->x = new_var;
            d->y = s->y * sy;
            d++;
            s++;
        }
    }
    shape->points = points;
    for (i = 0; i < 2; i++) {
        points[i].x += dx;
    }
    (*((void (**)(Shape181700 *, s32, f32, u32)) njDrawTriangle2DSlot))(shape, 2, pri, 0x80000062);
    if (shadow) {
        for (i = 0; i <= (4 - 1); i++) {
            points[i].x += 1.0f;
        }
        (*((void (**)(Shape181700 *, s32, f32, u32)) njDrawTriangle2DSlot))(shape, 2, pri, 0x80000062);
        for (i = 0; i < 4; i++) {
            (*(points + i)).y += 1.0f;
        }
        (*((void (**)(Shape181700 *, s32, f32, u32)) njDrawTriangle2DSlot))(shape, 2, pri, 0x80000062);
        for (i = 0; i < 4; i++) {
            points[i].x -= 1.0f;
        }
        (*((void (**)(Shape181700 *, s32, f32, u32)) njDrawTriangle2DSlot))(shape, 2, pri, 0x80000062);
    }
    shape->points = old;
}
