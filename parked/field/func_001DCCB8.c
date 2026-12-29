/* score 295. The stores into the new shape come in another order. */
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
    r += cr;
    if (((dx * dx) + (dz * dz)) < (r * r)) {
        HitList *list = mapBorderHitList;
        s32 n = list->count;
        HitShape *s = &list->shapes[n];
        do {
        }
        while (0);
        s->type = 2;
        do {
        }
        while (0);
        s->c.r = cr;
        s->c.y = y;
        s->c.z = z;
        s->c.x = x;
        list->count = n + 1;
    }
}
