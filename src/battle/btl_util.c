/* The battle's small tools: sort and key lists, colour conversion, segment intersection. */
#pragma oldas
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

#define NORMALIZE (*(void (**)(f32 *))njUnitVectorSlot)

typedef struct {
    s32 unk0[3];
} Item10AE68;

typedef struct {
    Item10AE68 *items;
    void **order;
    s32 used;
    s32 count;
} List10AE68;

typedef struct {
    void *items;
    void *order;
} List0010AED8;

typedef struct {
    void *items;
    void *order;
} List0010AF88;

typedef struct {
    s32 unk0[3];
} Item10AFD0;

typedef struct {
    Item10AFD0 *items;
    void **keys;
    void **order;
    s32 count;
} List10AFD0;

typedef struct {
    void *items;
    void *keys;
    void *order;
} List0010B058;

typedef struct {
    s32 unk0[2];
} Item10B0B0;

typedef struct {
    Item10B0B0 *items;
    void **keys;
    void **order;
    s32 count;
} List10B0B0;

typedef struct {
    void *items;
    void *keys;
    void *order;
} List0010B130;

typedef union {
    u32 value;
    struct {
        u32 b : 8;
        u32 g : 8;
        u32 r : 8;
        u32 a : 8;
    } part;
} Colour0010B188;

typedef struct BtlSeg {
    f32 x0, z0;
    f32 x1, z1;
} BtlSeg;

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

extern f32 func_0010AF00(f32);

/* Makes room for `count` items and their drawing order. */
void BtlSortListAlloc12(List10AE68 *list, s32 count) {
    s32 order;

    list->items = (Item10AE68 *)memAlloc(count * sizeof(Item10AE68));
    order = memAlloc(count * 4);
    list->count = count;
    list->order = (void **)order;
    list->used = 0;
}

void BtlSortListFree12(List0010AED8 *list) {
    memFree(list->items);
    memFree(list->order);
    NO_TAIL_CALL();
}

void BtlSortListAlloc(void *arg0, s32 arg1) {
    s32 temp_v0;

    (*(s32 *)((u8 *)(arg0) + 0)) = memAlloc(arg1 * 8);
    temp_v0 = memAlloc(arg1 * 4);
    (*(s32 *)((u8 *)(arg0) + 0xC)) = arg1;
    (*(s32 *)((u8 *)(arg0) + 4)) = temp_v0;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
}

void BtlSortListFree(List0010AF88 *list) {
    memFree(list->items);
    memFree(list->order);
    NO_TAIL_CALL();
}

void BtlKeyListAlloc12(List10AFD0 *list, s32 count) {
    list->items = mAlloc(count * sizeof(Item10AFD0));
    list->keys = mAlloc(count * 4);
    list->order = mAlloc(count * 4);
    list->count = count;
}

void BtlKeyListFree12(List0010B058 *list) {
    memFree(list->items);
    memFree(list->keys);
    memFree(list->order);
    NO_TAIL_CALL();
}

void BtlKeyListAlloc8(List10B0B0 *list, s32 count) {
    list->items = mAlloc(count * sizeof(Item10B0B0));
    list->keys = mAlloc(count * 4);
    list->order = mAlloc(count * 4);
    list->count = count;
}

void BtlKeyListFree8(List0010B130 *list) {
    memFree(list->items);
    memFree(list->keys);
    memFree(list->order);
    NO_TAIL_CALL();
}

u32 UtilHsvToRgb(s32 hue, f32 saturation, f32 value) {
    Colour0010B188 colour;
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
        colour.part.r = (s32)(value * 255.0f);
        colour.part.g = (s32)(t * 255.0f);
        colour.part.b = (s32)(p * 255.0f);
        break;
    case 1:
        colour.part.r = (s32)(q * 255.0f);
        colour.part.g = (s32)(value * 255.0f);
        colour.part.b = (s32)(p * 255.0f);
        break;
    case 2:
        colour.part.r = (s32)(p * 255.0f);
        colour.part.g = (s32)(value * 255.0f);
        colour.part.b = (s32)(t * 255.0f);
        break;
    case 3:
        colour.part.r = (s32)(p * 255.0f);
        colour.part.g = (s32)(q * 255.0f);
        colour.part.b = (s32)(value * 255.0f);
        break;
    case 4:
        colour.part.r = (s32)(t * 255.0f);
        colour.part.g = (s32)(p * 255.0f);
        colour.part.b = (s32)(value * 255.0f);
        break;
    case 5:
        colour.part.r = (s32)(value * 255.0f);
        colour.part.g = (s32)(p * 255.0f);
        colour.part.b = (s32)(q * 255.0f);
        break;
    }
    colour.part.a = 0xFF;
    return colour.value;
}

/* Splits a colour into hue (an angle, 0x10000 a turn), saturation and value. */
void UtilRgbToHsv(u32 colour, s32 *hue, f32 *saturation, f32 *value) {
    s32 r = colour & 0xFF;
    u32 g = (colour >> 8) & 0xFF;
    u32 b = (colour >> 16) & 0xFF;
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
    d = njSqrt((x - circle->x) * (x - circle->x) + (y - circle->y) * (y - circle->y));
    hit = 0;
    if (circle->radius < d) {
        return 0;
    }
    half = njSqrt(circle->radius * circle->radius - d * d);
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
