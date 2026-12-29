/* The battle's small tools: lists of points for Ninja's drawing functions,
 * colours, and lines and circles on the ground. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_util.h"

void BtlSortListAlloc12(NJS_POINT3COL *list, s32 num) {
    list->p = (NJS_VECTOR *)memAlloc(num * sizeof(NJS_VECTOR));
    list->col = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->tex = NULL;
    list->num = num;
}

void BtlSortListFree12(NJS_POINT3COL *list) {
    memFree(list->p);
    memFree(list->col);
}

void BtlSortListAlloc(NJS_POINT2COL *list, s32 num) {
    list->p = (NJS_POINT2 *)memAlloc(num * sizeof(NJS_POINT2));
    list->col = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->num = num;
    list->tex = NULL;
}

void BtlSortListFree(NJS_POINT2COL *list) {
    memFree(list->p);
    memFree(list->col);
}

void BtlKeyListAlloc12(NJS_POINT3COL *list, s32 num) {
    list->p = (NJS_VECTOR *)memAlloc(num * sizeof(NJS_VECTOR));
    list->col = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->tex = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->num = num;
}

void BtlKeyListFree12(NJS_POINT3COL *list) {
    memFree(list->p);
    memFree(list->col);
    memFree(list->tex);
}

void BtlKeyListAlloc8(NJS_POINT2COL *list, s32 num) {
    list->p = (NJS_POINT2 *)memAlloc(num * sizeof(NJS_POINT2));
    list->col = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->tex = (NJS_COLOR *)memAlloc(num * sizeof(NJS_COLOR));
    list->num = num;
}

void BtlKeyListFree8(NJS_POINT2COL *list) {
    memFree(list->p);
    memFree(list->col);
    memFree(list->tex);
}

u32 UtilHsvToRgb(s32 hue, f32 saturation, f32 value) {
    NJS_COLOR color;
    f32 angle;
    f32 part;
    f32 p;
    f32 q;
    f32 t;
    s32 sector;

    if (saturation < 0.0f) {
        saturation = 0.0f;
    }
    if (saturation > 1.0f) {
        saturation = 1.0f;
    }
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value > 1.0f) {
        value = 1.0f;
    }
    hue &= 0xFFFF;
    angle = hue / 10922.667f;
    part = njFraction(angle);
    sector = (s32)floorf(angle);
    p = value * (1.0f - saturation);
    q = value * (1.0f - saturation * part);
    t = value * (1.0f - saturation * (1.0f - part));
    switch (sector) {
    case 0:
        color.argb.r = (s32)(value * 255.0f);
        color.argb.g = (s32)(t * 255.0f);
        color.argb.b = (s32)(p * 255.0f);
        break;
    case 1:
        color.argb.r = (s32)(q * 255.0f);
        color.argb.g = (s32)(value * 255.0f);
        color.argb.b = (s32)(p * 255.0f);
        break;
    case 2:
        color.argb.r = (s32)(p * 255.0f);
        color.argb.g = (s32)(value * 255.0f);
        color.argb.b = (s32)(t * 255.0f);
        break;
    case 3:
        color.argb.r = (s32)(p * 255.0f);
        color.argb.g = (s32)(q * 255.0f);
        color.argb.b = (s32)(value * 255.0f);
        break;
    case 4:
        color.argb.r = (s32)(t * 255.0f);
        color.argb.g = (s32)(p * 255.0f);
        color.argb.b = (s32)(value * 255.0f);
        break;
    case 5:
        color.argb.r = (s32)(value * 255.0f);
        color.argb.g = (s32)(p * 255.0f);
        color.argb.b = (s32)(q * 255.0f);
        break;
    }
    color.argb.a = 0xFF;
    return color.color;
}

void UtilRgbToHsv(u32 color, s32 *hue, f32 *saturation, f32 *value) {
    s32 r = color & 0xFF;
    u32 g = (color >> 8) & 0xFF;
    u32 b = (color >> 16) & 0xFF;
    s32 high;
    s32 low;
    s32 delta;
    f32 h;

    high = (s16)g;
    if (high < b) {
        high = b;
    }
    if (high < r) {
        high = r;
    }
    low = b < g ? b : g;
    if ((s16)r < low) {
        low = (s16)r;
    }
    *value = high / 255.0f;
    delta = high - low;
    if (high == 0 || delta == 0) {
        *saturation = 0.0f;
        *hue = 0;
        return;
    }
    *saturation = (f32)delta / (f32)high;
    if ((s16)b == high) {
        h = (f32)(s32)(g - (s16)r) / (f32)delta;
    } else if (g == high) {
        h = (f32)((s16)r - (s16)b) / (f32)delta + 2.0f;
    } else if (r == high) {
        h = (f32)(s32)(b - g) / (f32)delta + 4.0f;
    }
    *hue = (s32)(h * 10922.6669921875f) & 0xFFFF;
}

s32 BtlSegIntersect(GroundPoint *out, GroundLine *a, GroundLine *b) {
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
    if (out != NULL) {
        out->x = x;
        out->z = y;
    }
    return 1;
}

s32 BtlCircleSegIntersect(GroundCrossing *out, GroundCircle *circle, GroundLine *line) {
    GroundPoint end[2];         /* also a vector, with end[1].x for its z */
    NJS_VECTOR normal;
    GroundCrossing cross;
    f32 x, y;
    f32 dx, dy, ex, ey;
    f32 m1, m2, c1, c2;
    f32 d;
    f32 half;
    s32 hit;

    normal.x = line->z0 - line->z1;
    normal.y = line->x1 - line->x0;
    normal.z = 0.0f;
    njUnitVector(&normal);
    end[0].x = circle->x + normal.x * circle->radius;
    end[0].z = circle->z + normal.y * circle->radius;
    end[1].x = circle->x - normal.x * circle->radius;
    end[1].z = circle->z - normal.y * circle->radius;
    dy = line->z1 - line->z0;
    dx = line->x1 - line->x0;
    ex = end[1].x - end[0].x;
    ey = end[1].z - end[0].z;
    m1 = dy / dx;
    m2 = ey / ex;
    c2 = end[0].z - m2 * end[0].x;
    c1 = line->z0 - m1 * line->x0;
    if (dx == 0.0f || ey == 0.0f) {
        x = line->x0;
        y = end[0].z;
    } else if (ex == 0.0f || dy == 0.0f) {
        x = end[0].x;
        y = line->z0;
    } else {
        x = (c2 - c1) / (m1 - m2);
        y = m1 * x + c1;
    }
    d = njSqrt((x - circle->x) * (x - circle->x) + (y - circle->z) * (y - circle->z));
    hit = 0;
    if (circle->radius < d) {
        return 0;
    }
    half = njSqrt(circle->radius * circle->radius - d * d);
    end[0].x = line->x1 - line->x0;
    end[0].z = line->z1 - line->z0;
    end[1].x = 0.0f;
    njUnitVector(end);
    cross.far.x = x + end[0].x * half;
    cross.far.z = y + end[0].z * half;
    cross.near.x = x - end[0].x * half;
    cross.near.z = y - end[0].z * half;
    if (line->x1 - line->x0 == 0.0f) {
        if ((line->z0 <= cross.far.z && cross.far.z <= line->z1) || (cross.far.z <= line->z0 && line->z1 <= cross.far.z)) {
            hit = 1;
        }
        if ((line->z0 <= cross.near.z && cross.near.z <= line->z1) || (cross.near.z <= line->z0 && line->z1 <= cross.near.z)) {
            hit ^= 2;
        }
    } else {
        if ((line->x0 <= cross.far.x && cross.far.x <= line->x1) || (cross.far.x <= line->x0 && line->x1 <= cross.far.x)) {
            hit = 1;
        }
        if ((line->x0 <= cross.near.x && cross.near.x <= line->x1) || (cross.near.x <= line->x0 && line->x1 <= cross.near.x)) {
            hit ^= 2;
        }
    }
    if (out != NULL) {
        *out = cross;
    }
    return hit;
}
