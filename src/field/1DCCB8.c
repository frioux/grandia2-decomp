#include "common.h"

typedef struct Circle {
    f32 x;
    f32 y;
    f32 z;
    f32 r;
} Circle;
typedef struct HitShape {
    s32 type;
    s32 pad4;
    Circle c;
    s32 pad18;
} HitShape;
typedef struct HitList {
    s32 count;
    HitShape shapes[1];
} HitList;
extern HitList *mapBorderHitList;

void MapWallSlideSegment(Circle *c, f32 *pos, f32 r) {
    f32 y = c->y;
    f32 z = c->z;
    f32 x = c->x;
    f32 cr = c->r;
    f32 dx = pos[0] - x;
    f32 dz = pos[2] - z;
    f32 sum = cr + r;
    if (dx * dx + dz * dz < sum * sum) {
        HitList *list = mapBorderHitList;
        s32 n = list->count;
        HitShape *s = &list->shapes[n];
        Circle *to = &s->c;
        s->type = 2;
        to->x = x;
        to->y = y;
        to->z = z;
        to->r = cr;
        list->count = n + 1;
    }
}
