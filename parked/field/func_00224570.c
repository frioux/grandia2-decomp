/* score 4455 - 7 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} S224570Line;
typedef struct  {
    f32 x;
    f32 y;
} S224570Point;

inline static f32 length(double v) {
    if (v < 0.0) {
        v = 0.0 - v;
    }
    return v;
}

s32 FldRainTriSideTest(S224570Line *line, S224570Point *p, S224570Point *q) {
    f32 x0 = line->x0;
    f32 x1 = line->x1;
    f32 x0b = x0;
    s32 y0 = line->y0;
    f32 dx = length(x1 - x0);
    f32 y1 = line->y1;
    s32 y0b = y0;
    f32 dy = length(y1 - y0);
    f32 slope;
    f32 base;
    do {
        if ((dx == 0.0f) && (dy == 0.0f)) {
            return 0;
        }
    }
    while (0);
    if (dx == 0.0f) {
        return ((x0 <= p->x) && (x0b <= q->x)) || ((p->x < x0b) && (q->x < x0b));
    }
    if (dy == 0.0f) {
        return ((y0 <= p->y) && (y0b <= q->y)) || ((p->y < y0b) && (q->y < y0b));
    }
    if (dy < dx) {
        slope = (y1 - y0) / (x1 - x0);
        base = (-(slope * x0)) + y0;
        return ((((slope * p->x) + base) <= p->y) && (((slope * q->x) + base) <= q->y)) || ((p->y < ((slope * p->x) + base)) && (q->y < ((slope * q->x) + base)));
    }
    slope = (x1 - x0) / (y1 - y0);
    base = (-(slope * y0)) + x0;
    return ((((slope * p->y) + base) <= p->x) && (((slope * q->y) + base) <= q->x)) || ((p->x < ((slope * p->y) + base)) && (q->x < ((slope * q->y) + base)));
}
