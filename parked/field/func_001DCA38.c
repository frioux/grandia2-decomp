/* score 950. The position is read through a copy of its pointer. */
#include "common.h"
#include "slots.h"

typedef struct Point {
    f32 x;
    f32 y;
    f32 z;
} Point;

typedef struct Border {
    s32 count;
    f32 x;
    f32 z;
    f32 reach;
    Point points[1];
} Border;

typedef struct Wall {
    Point *p0;
    Point *p1;
    f32 dx;
    f32 dz;
    f32 len;
} Wall;

typedef struct Near {
    s32 kind;
    f32 dist;
    Wall wall;
} Near;

typedef struct NearList {
    s32 count;
    Near items[1];
} NearList;

extern NearList *mapBorderHitList;

#define SQRT(x) sqrtf(x)

static inline void Offset(Point *p, f32 x, f32 z, f32 *dx, f32 *dz) {
    *dx = p->x - x;
    *dz = p->z - z;
}

static inline f32 FlatDistance(f32 x, f32 z, Point *p) {
    f32 dz = p->z - z;
    f32 dx = p->x - x;

    return SQRT(dx * dx + dz * dz);
}

/* Files the sides of a border that a circle reaches. */
void MapWallSlideCylinder(Border *b, Point *pos, f32 r) {
    Point *p1 = b->points;
    s32 i;
    f32 away = FlatDistance(b->x, b->z, pos);

    if (b->reach + r < away) {
        return;
    }
    for (i = 1; i < b->count; i++) {
        Point *p0 = p1;
        f32 x = p0->x;
        f32 z = p0->z;
        f32 qx, qz, ex, ez, len2, len, inv, d, along;

        p1 = &b->points[i];
        qx = pos->x - x;
        qz = pos->z - z;
        ex = p1->x - x;
        ez = p1->z - z;
        len2 = ex * ex + ez * ez;

        if (len2 < 1.0f) {
            continue;
        }
        len = SQRT(len2);
        inv = 1.0f / len;
        d = __builtin_fabsf((-ez * qx + ex * qz) * inv);
        if (!(d <= r)) {
            continue;
        }
        along = (qx * ex + qz * ez) * inv;
        if (len < along) {
            qx -= ex;
            qz -= ez;
            d = SQRT(qx * qx + qz * qz);
            if (r < d) {
                continue;
            }
            d = __builtin_fabsf(d);
        } else if (along < 0.0f) {
            d = SQRT(qx * qx + qz * qz);
            if (r < d) {
                continue;
            }
            d = __builtin_fabsf(d);
        }
        {
            Near *n = &mapBorderHitList->items[mapBorderHitList->count];

            n->kind = 1;
            n->dist = d;
            n->wall.p0 = p0;
            mapBorderHitList->count++;
            n->wall.len = len;
            n->wall.dx = ex * inv;
            n->wall.dz = ez * inv;
            n->wall.p1 = p1;
        }
    }
}
