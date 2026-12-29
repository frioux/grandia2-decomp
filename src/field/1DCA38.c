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

/* Files the sides of a border that a circle reaches. */
void MapWallSlideCylinder(Border *b, Point *pos, f32 r) {
    Point *p1 = b->points;
    Point *p;
    f32 t, z;
    s32 i;
    f32 dx, dz, away;

    p = pos;
    dx = b->x;
    dz = b->z;
    t = p->x;
    z = p->z;
    t -= dx;
    dz = z - dz;
    away = SQRT(t * t + dz * dz);

    if (b->reach + r < away) {
        return;
    }
    for (i = 1; i < b->count; i++) {
        Point *p0 = p1;
        f32 qx, qz, ex, ez, len, inv, d, along;

        p1 = &b->points[i];
        p = p0;
        t = p->x;
        z = p->z;
        p = pos;
        qx = p->x;
        qz = p->z;
        qx -= t;
        qz -= z;
        p = p1;
        ex = p->x;
        ez = p->z;
        ex -= t;
        ez -= z;
        t = ex * ex + ez * ez;

        if (t < 1.0f) {
            continue;
        }
        len = SQRT(t);
        inv = 1.0f / len;
        t = -ez;
        d = __builtin_fabsf((t * qx + ex * qz) * inv);
        if (!(d <= r)) {
            continue;
        }
        along = (qx * ex + qz * ez) * inv;
        if (len < along) {
            qx -= ex;
            qz -= ez;
            away = SQRT(qx * qx + qz * qz);
            if (r < away) {
                continue;
            }
            d = __builtin_fabsf(away);
        } else if (along < 0.0f) {
            away = SQRT(qx * qx + qz * qz);
            if (r < away) {
                continue;
            }
            d = __builtin_fabsf(away);
        }
        {
            Near *n = &mapBorderHitList->items[mapBorderHitList->count];
            Wall *w = &n->wall;

            n->kind = 1;
            n->dist = d;
            w->p0 = p0;
            mapBorderHitList->count++;
            w->len = len;
            w->dx = ex * inv;
            w->dz = ez * inv;
            w->p1 = p1;
        }
    }
}
