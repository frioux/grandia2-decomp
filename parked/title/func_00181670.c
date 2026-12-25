/* Parked: score 170. Two temporaries are in other registers. */
#include "common.h"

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

extern Mode D_0018CFA8[];
extern s32 D_00187C10;

void func_00181670(Shape *shape, s32 arg1) {
    Point *point = shape->points;
    u32 i;

    for (i = 0; i < shape->count; i++, point++) {
        f32 x = point->x;
        f32 y = point->y;

        y *= D_0018CFA8[D_00187C10].bottom;
        x *= D_0018CFA8[D_00187C10].x;
        point->y = y;
        point->x = x;
    }
    (*(void (**)(Shape *, s32))0x100648)(shape, arg1);
}
