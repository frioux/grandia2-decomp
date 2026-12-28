#include "common.h"

typedef struct BtlSeg {
    f32 x0, z0;
    f32 x1, z1;
} BtlSeg;
s32 BtlSegIntersect(f32 *out, BtlSeg *a, BtlSeg *b) {
    f32 ax0, ay0, ax1, ay1, bx0, by0, bx1, by1;
    f32 dxa, dya, dxb, dyb;
    f32 ma, mb, ca, cb;
    f32 x, y, d;

    ax0 = a->x0; ay0 = a->z0; ax1 = a->x1; ay1 = a->z1;
    bx0 = b->x0; by0 = b->z0; bx1 = b->x1; by1 = b->z1;
    dya = a->z1 - a->z0;
    dxa = a->x1 - a->x0;
    dyb = b->z1 - b->z0;
    dxb = b->x1 - b->x0;
    ma = dya / dxa;
    mb = dyb / dxb;
    ca = a->z0 - ma * a->x0;
    cb = b->z0 - mb * b->x0;
    if (dxa == 0.0f) {
        if (dxb == 0.0f) {
            return 0;
        }
        x = a->x0;
        y = mb * x + cb;
    } else if (dxb == 0.0f) {
        x = b->x0;
        y = ma * x + ca;
    } else if (dya == 0.0f) {
        if (dyb == 0.0f) {
            return 0;
        }
        y = a->z0;
        x = (y - cb) / mb;
    } else if (dyb == 0.0f) {
        y = b->z0;
        x = (y - ca) / ma;
    } else {
        d = ma - mb;
        if (d == 0.0f) {
            return 0;
        }
        x = (cb - ca) / d;
        y = ma * x + ca;
    }
    if ((a->x0 < x && a->x1 < x) || (x < a->x0 && x < a->x1) ||
        (a->z0 < y && a->z1 < y) || (y < a->z0 && y < a->z1) ||
        (b->x0 < x && b->x1 < x) || (x < b->x0 && x < b->x1) ||
        (b->z0 < y && b->z1 < y) || (y < b->z0 && y < b->z1)) {
        return 0;
    }
    if (out != ((void *)0)) {
        out[0] = x;
        out[1] = y;
    }
    return 1;
}

typedef struct {
    f32 x, y;
} Point0010B770;

typedef struct {
    f32 x, y, radius;
} Circle0010B770;

typedef struct {
    f32 x0, y0, x1, y1;
} Segment0010B770;

typedef struct {
    Point0010B770 a, b;
} Pair0010B770;

#define NORMALIZE (*(void (**)(f32 *))0x100AA4)
#define SQRT (*(f32 (**)(f32))0x100A4C)

/* Where a segment's line crosses a circle; bits say which crossings are on the segment. */
s32 BtlCircleSegIntersect(Point0010B770 *out, Circle0010B770 *circle, Segment0010B770 *seg) {
    Point0010B770 end[2];
    f32 normal[3];
    Point0010B770 cross[2];
    f32 x, y;
    f32 dx, dy, ex, ey;
    f32 m1, m2, c1, c2;
    f32 d;
    f32 half;
    s32 hit;

    normal[0] = seg->y0 - seg->y1;
    normal[1] = seg->x1 - seg->x0;
    normal[2] = 0.0f;
    NORMALIZE(normal);
    end[0].x = circle->x + normal[0] * circle->radius;
    end[0].y = circle->y + normal[1] * circle->radius;
    end[1].x = circle->x - normal[0] * circle->radius;
    end[1].y = circle->y - normal[1] * circle->radius;
    dy = seg->y1 - seg->y0;
    dx = seg->x1 - seg->x0;
    ex = end[1].x - end[0].x;
    ey = end[1].y - end[0].y;
    m1 = dy / dx;
    m2 = ey / ex;
    c2 = end[0].y - m2 * end[0].x;
    c1 = seg->y0 - m1 * seg->x0;
    if (dx == 0.0f || ey == 0.0f) {
        x = seg->x0;
        y = end[0].y;
    } else if (ex == 0.0f || dy == 0.0f) {
        x = end[0].x;
        y = seg->y0;
    } else {
        x = (c2 - c1) / (m1 - m2);
        y = m1 * x + c1;
    }
    d = SQRT((x - circle->x) * (x - circle->x) + (y - circle->y) * (y - circle->y));
    hit = 0;
    if (circle->radius < d) {
        return 0;
    }
    half = SQRT(circle->radius * circle->radius - d * d);
    end[0].x = seg->x1 - seg->x0;
    end[0].y = seg->y1 - seg->y0;
    end[1].x = 0.0f;
    NORMALIZE(&end[0].x);
    cross[0].x = x + end[0].x * half;
    cross[0].y = y + end[0].y * half;
    cross[1].x = x - end[0].x * half;
    cross[1].y = y - end[0].y * half;
    if (seg->x1 - seg->x0 == 0.0f) {
        if ((seg->y0 <= cross[0].y && cross[0].y <= seg->y1) || (cross[0].y <= seg->y0 && seg->y1 <= cross[0].y)) {
            hit = 1;
        }
        if ((seg->y0 <= cross[1].y && cross[1].y <= seg->y1) || (cross[1].y <= seg->y0 && seg->y1 <= cross[1].y)) {
            hit ^= 2;
        }
    } else {
        if ((seg->x0 <= cross[0].x && cross[0].x <= seg->x1) || (cross[0].x <= seg->x0 && seg->x1 <= cross[0].x)) {
            hit = 1;
        }
        if ((seg->x0 <= cross[1].x && cross[1].x <= seg->x1) || (cross[1].x <= seg->x0 && seg->x1 <= cross[1].x)) {
            hit ^= 2;
        }
    }
    if (out != NULL) {
        *(Pair0010B770 *)out = *(Pair0010B770 *)cross;
    }
    return hit;
}
