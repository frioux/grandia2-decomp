/* Parked: score 170. Two temporaries are in other registers. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    Point *points;
    u8 unk4[8];
    u32 count;
} Shape;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;

void DrawPolygon2DScaled(Shape *shape, s32 arg1, s32 arg2) {
    Point *point = shape->points;
    u32 i;

    for (i = 0; i < shape->count; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].top;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(Shape *, s32, s32))njDrawPolygon2DSlot)(shape, arg1, arg2);
}

void DrawPolygon2DScaledSpriteY(Shape *shape, s32 arg1, s32 arg2) {
    Point *point = shape->points;
    u32 i;

    for (i = 0; i < shape->count; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;
//P
        x *= titleScreenScale[titleScreenScaleIndex].x;
        y *= titleScreenScale[titleScreenScaleIndex].bottom;
//E
        point->y = y;
        point->x = x;
    }
    (*(void (**)(Shape *, s32, s32))njDrawPolygon2DSlot)(shape, arg1, arg2);
}
