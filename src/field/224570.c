#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Point2;

typedef struct {
    Point2 from;
    Point2 to;
} Line2;

/* whether two points lie on the same side of a line */
s32 FldRainTriSideTest(Line2 *line, Point2 *p, Point2 *q) {
    f32 dx, dy;
    double a;
    f32 slope, base;
    f32 atQ;

    a = line->to.x - line->from.x;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dx = a;
    a = line->to.y - line->from.y;
    if (a < 0.0) {
        a = 0.0 - a;
    }
    dy = a;
    if (dx == 0.0f && dy == 0.0f) {
        return 0;
    }
    if (dx == 0.0f) {
        if ((line->from.x <= p->x && line->from.x <= q->x) || (p->x < line->from.x && q->x < line->from.x))
            return 1;
        return 0;
    }
    if (dy == 0.0f) {
        if ((line->from.y <= p->y && line->from.y <= q->y) || (p->y < line->from.y && q->y < line->from.y))
            return 1;
        return 0;
    }
    if (dy < dx) {
        dx = line->to.x - line->from.x;
        dy = line->to.y - line->from.y;
        slope = dy / dx;
        base = -(slope * line->from.x) + line->from.y;
        atQ = slope * q->x + base;
        if (slope * p->x + base <= p->y) {
            if (q->y < atQ)
                return 0;
        } else {
            if (atQ <= q->y)
                return 0;
        }
    } else {
        dx = line->to.x - line->from.x;
        dy = line->to.y - line->from.y;
        slope = dx / dy;
        base = -(slope * line->from.y) + line->from.x;
        atQ = slope * q->y + base;
        if (slope * p->y + base <= p->x) {
            if (q->x < atQ)
                return 0;
        } else {
            if (atQ <= q->x)
                return 0;
        }
    }
    return 1;
}
