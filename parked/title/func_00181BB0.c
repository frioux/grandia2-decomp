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

extern Mode titleScreenScale[];
extern s32 titleScreenScaleIndex;


typedef struct {
    u8 unk0[4];
    Point min;
    Point max;
} Box;

void SetScreenScaled(Box *box) {
    f32 minx = box->min.x;
    f32 maxx = box->max.x;
    f32 miny = box->min.y;
    f32 maxy = box->max.y;
    f32 sx = titleScreenScale[titleScreenScaleIndex].x;
    f32 sy = titleScreenScale[titleScreenScaleIndex].top;
    minx *= sx;
    maxx *= sx;
    miny *= sy;
    maxy *= sy;
    box->max.x = maxx;
    box->max.y = maxy;
    box->min.x = minx;
    box->min.y = miny;
    (*(void (**)(Box *))njSetScreenSlot)(box);
}
