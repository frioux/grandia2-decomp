// Parked: score 230.
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode D_0018CFA8[];
extern s32 D_00187C10;


typedef struct {
    u8 unk0[4];
    Point min;
    Point max;
} Box;

void func_00181BB0(Box *box) {
    f32 minx = box->min.x;
    f32 maxx = box->max.x;
    f32 miny = box->min.y;
    f32 maxy = box->max.y;
    f32 sx = D_0018CFA8[D_00187C10].x;
    f32 sy = D_0018CFA8[D_00187C10].top;
    minx *= sx;
    maxx *= sx;
    miny *= sy;
    maxy *= sy;
    box->max.x = maxx;
    box->max.y = maxy;
    box->min.x = minx;
    box->min.y = miny;
    (*(s32 (**)(Box *))njSetScreenSlot)(box);
}
