/*
 * Screen wipes between scenes: slides, bars and the shattering screen.
 */

#include "common.h"
#include "field_heap.h"
#include "field_wipe.h"
#include "ninja.h"
#include "slots.h"

#define JITTER (syRand() * (1.0f / 32768.0f) * 20.0f - 10.0f)

/* where a slide starts and which way it goes */
typedef struct {
    f32 speed; /* 1 or -1 */
    f32 x;
} WipeSlideRow;

typedef struct {
    f32 speedX;
    f32 speedY;
    f32 x;
    f32 y;
} WipeDiagonalRow;

/* The strips take the address of the slot njDrawPolygon is called through: with the call written
 * out in them the compiler does not keep it from one to the next. */

#define SHARD_COLUMNS 20
#define SHARD_ROWS    15
#define SHARDS        (SHARD_COLUMNS * SHARD_ROWS * 2)

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    s32 flags; /* bit 0: still there */
    Point corners[3];
} Shard;

extern GphWipe gphWipe;
extern s8 gFieldPlayFramesThisTick;
extern void NoteLogAdd(s32, s32);
extern WipeSlideRow gWipeSlideTable[];
extern void *gFieldWorkBuffer;
extern WipeDiagonalRow gWipeDiagonalTable[];
extern Shard *gGphWipeShards;
extern Point (*gGphWipeShatterPoints)[SHARD_COLUMNS + 1];

void WipeDrawSlide(GphWipe *wipe);
void WipeDrawDiagonal(GphWipe *wipe);
void WipeDrawBars(GphWipe *wipe);
void WipeDrawSides(GphWipe *wipe);
void WipeDrawSlideFast(GphWipe *wipe);

/* starts a wipe, from its first frame */
s32 GphWipeStart(s32 type, s32 dir, s32 in) {
    gphWipe.active = 1;
    gphWipe.type = type;
    gphWipe.dir = dir;
    gphWipe.in = in;
    gphWipe.step = 0;
    gphWipe.state = 0;
}

void GphWipeStop(void) {
    gphWipe.active = 0;
    gphWipe.type = 0;
    gphWipe.dir = 0;
    gphWipe.in = 0;
    gphWipe.step = 0;
    gphWipe.state = 0;
}

GphWipe *WipeGet(void) {
    return &gphWipe;
}

/* draws the wipe there is and moves it on by a frame */
void WipeUpdate(void) {
    s32 type;

    if (gphWipe.active == 0) {
        return;
    }
    type = gphWipe.type;
    if ((u32) type > WIPE_SLIDE_FAST) {
        NoteLogAdd(0x90000, 0);
        gphWipe.active = 0;
        return;
    }
    /* WIPE_SHATTER has no case, so its wipe is never drawn (looks unintended) */
    switch (type) {
    case WIPE_DIAGONAL:
        WipeDrawDiagonal(&gphWipe);
        break;
    case WIPE_BARS:
        WipeDrawBars(&gphWipe);
        break;
    case WIPE_SIDES:
        WipeDrawSides(&gphWipe);
        break;
    case WIPE_SLIDE:
    case WIPE_SLIDE_2:
        WipeDrawSlide(&gphWipe);
        break;
    case WIPE_SLIDE_FAST:
        WipeDrawSlideFast(&gphWipe);
        break;
    }
    if (gFieldPlayFramesThisTick != 0 && gphWipe.state != WIPE_DONE) {
        gphWipe.step++;
    }
}

void WipeDrawSlide(GphWipe *wipe) {
    NJS_POLYGON_VTX *p;
    f32 amount = wipe->step;
    f32 width = amount * 20.0f;
    s32 row = ((wipe->in << 1) & 2) + (wipe->dir & 1);
    f32 speed = gWipeSlideTable[row].speed;
    f32 base = gWipeSlideTable[row].x;
    f32 top = 0.0f;
    f32 left;

    p = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        wipe->state = WIPE_DONE;
    }
    if (amount != top) {
        left = base + (width * speed);
    } else {
        left = base;
    }
    p[0].col = 0;
    p[1].col = 0;
    p[2].col = 0;
    p[3].col = 0;
    p[0].x = left;
    p[0].y = top;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = top + 480.0f;
    p[1].z = 0.75f;
    p[2].x = left + 640.0f;
    p[2].y = top;
    p[2].z = 0.75f;
    p[3].x = left + 640.0f;
    p[3].y = top + 480.0f;
    p[3].z = 0.75f;
    SLOT_AS_INT(njDrawPolygon)(p, 4, 0);
}

void WipeDrawDiagonal(GphWipe *wipe) {
    NJS_POLYGON_VTX *v;
    f32 amount = wipe->step;
    f32 width = amount * 20.0f;
    s32 row = ((wipe->in * 4) & 4) + (wipe->dir & 3);
    f32 speedX = gWipeDiagonalTable[row].speedX;
    f32 speedY = gWipeDiagonalTable[row].speedY;
    f32 startX = gWipeDiagonalTable[row].x;
    f32 startY = gWipeDiagonalTable[row].y;
    f32 left = 0.0f;
    f32 top;
    f32 bottom;
    top = left;
    v = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        wipe->state = WIPE_DONE;
    }
    if (amount == top) {
        left = startX;
        top = startY;
    } else {
        left = startX + (width * speedX);
        top = startY + ((width * speedY) * 0.75f);
    }
    v[0].col = 0;
    v[1].col = 0;
    bottom = top + 480.0f;
    v[2].col = 0;
    v[3].col = 0;
    v[0].x = left;
    v[0].y = top;
    v[0].z = 0.75f;
    v[1].x = left + 640.0f;
    v[1].y = bottom;
    v[1].z = 0.75f;
    v[2].x = left + 640.0f;
    v[2].y = top - 480.0f;
    v[2].z = 0.75f;
    v[3].x = left + 1280.0f;
    v[3].y = top;
    v[3].z = 0.75f;
    SLOT_AS_INT(njDrawPolygon)(v, 4, 0);
}

inline static void StripY(NJS_POLYGON_VTX *v, f32 y, s32 *draw) {
    v[0].col = 0;
    v[1].col = 0;
    v[2].col = 0;
    v[3].col = 0;
    v[0].x = 0.0f;
    v[0].y = y;
    v[0].z = 0.75f;
    v[1].x = 0.0f;
    v[1].y = y + 240.0f;
    v[1].z = 0.75f;
    v[2].x = 640.0f;
    v[2].y = y;
    v[2].z = 0.75f;
    v[3].x = 640.0f;
    v[3].y = y + 240.0f;
    v[3].z = 0.75f;
    ((__typeof__(njDrawPolygon)) *draw)(v, 4, 0);
}

void WipeDrawBars(GphWipe *wipe) {
    NJS_POLYGON_VTX *v;
    s32 *draw;
    f32 amount = wipe->step;
    f32 width = amount * 20.0f;
    s32 kind = wipe->in;
    f32 dir;
    f32 y0;
    f32 y1;
    f32 top;
    f32 bottom;

    v = gFieldWorkBuffer;
    if (240.0f <= width) {
        width = 240.0f;
        wipe->state = WIPE_DONE;
    }
    y1 = 240.0f;
    if (kind & 1) {
        dir = -1.0f;
        y0 = 0.0f;
    } else {
        dir = 1.0f;
        y0 = -240.0f;
        y1 = 480.0f;
    }
    if (amount == 0.0f) {
        top = y0;
        bottom = y1;
    } else {
        top = y0 + (width * dir);
        bottom = y1 - (width * dir);
    }
    draw = (s32 *) njDrawPolygonSlot;
    StripY(v, top, draw);
    StripY(v, bottom, draw);
}

inline static void StripX(NJS_POLYGON_VTX *v, f32 x, s32 color, s32 *draw) {
    v[0].col = color;
    v[1].col = color;
    v[2].col = color;
    v[3].col = color;
    v[0].x = x;
    v[0].y = 0.0f;
    v[0].z = 0.75f;
    v[1].x = x;
    v[1].y = 480.0f;
    v[1].z = 0.75f;
    v[2].x = x + 320.0f;
    v[2].y = 0.0f;
    v[2].z = 0.75f;
    v[3].x = x + 320.0f;
    v[3].y = 480.0f;
    v[3].z = 0.75f;
    ((__typeof__(njDrawPolygon)) *draw)(v, 4, 1);
}

void WipeDrawSides(GphWipe *wipe) {
    NJS_POLYGON_VTX *v;
    s32 *draw;
    f32 width;
    f32 amount;
    f32 dir;
    f32 x0;
    f32 x1;
    f32 left;
    f32 right;
    s32 kind;
    s32 alpha;
    s32 color;
    amount = wipe->step;
    kind = wipe->in;
    width = amount * 20.0f;
    v = gFieldWorkBuffer;
    if (320.0f <= width) {
        width = 320.0f;
        wipe->state = WIPE_DONE;
    }
    x1 = 320.0f;
    if (kind & 1) {
        dir = -1.0f;
        x0 = 0.0f;
    } else {
        dir = 1.0f;
        x0 = -320.0f;
        x1 = 640.0f;
    }
    if (amount == 0.0f) {
        left = x0;
        right = x1;
    } else {
        left = x0 + (width * dir);
        right = x1 - (width * dir);
    }
    alpha = 255.0f - (amount * 15.0f);
    if (alpha < 0) {
        alpha = 0;
    }
    color = alpha << 24;
    draw = (s32 *) njDrawPolygonSlot;
    StripX(v, left, color, draw);
    StripX(v, right, color, draw);
}

void GphWipeShardSet(Shard *shard, Point *a, Point *b, Point *c) {
    shard->flags = 1;
    shard->corners[0].x = a->x;
    shard->corners[0].y = a->y;
    shard->corners[1].x = b->x;
    shard->corners[1].y = b->y;
    shard->corners[2].x = c->x;
    shard->corners[2].y = c->y;
}

/* breaks the screen into shards that disappear at random; nothing calls it */
void GphWipeShatterDraw(GphWipe *wipe) {
    f32 *p;
    Shard *shard;
    NJS_POLYGON_VTX *v;
    Point (*points)[SHARD_COLUMNS + 1];
    f32 x, y;
    f32 time;
    s32 i, j, n;
    s32 left;

    switch (wipe->state) {
    case 0:
        gGphWipeShatterPoints = gFieldWorkBuffer;
        p = (f32 *) gFieldWorkBuffer;
        y = 0.0f;
        *p++ = 0.0f;
        *p++ = y;
        for (j = 1; j < SHARD_COLUMNS; j++) {
            x = j * 32.0f + JITTER;
            *p++ = x;
            *p++ = y;
        }
        *p++ = 640.0f;
        *p++ = 0.0f;
        for (j = 1; j < SHARD_ROWS; j++) {
            *p++ = 0.0f;
            *p++ = j * 32.0f;
            for (i = 1; i < SHARD_COLUMNS; i++) {
                x = i * 32.0f + JITTER;
                y = j * 32.0f + JITTER;
                *p++ = x;
                *p++ = y;
            }
            *p++ = 640.0f;
            *p++ = j * 32.0f;
        }
        y = 480.0f;
        *p++ = 0.0f;
        *p++ = y;
        for (j = 1; j < SHARD_COLUMNS; j++) {
            x = j * 32.0f + JITTER;
            *p++ = x;
            *p++ = y;
        }
        *p++ = 640.0f;
        *p++ = 480.0f;
        points = gGphWipeShatterPoints;
        if (gGphWipeShards == NULL) {
            gGphWipeShards = FieldHeapAlloc(672 * sizeof(Shard));
        }
        /* matching quirk: the points' cursor serves for the shards too; a Shard cursor of its own did not
         * match, stepped by ++, by two or after each call */
        p = (f32 *) gGphWipeShards;
        for (j = 0; j < SHARD_ROWS; j++) {
            for (i = 0; i < SHARD_COLUMNS; i++) {
                shard = (Shard *) p;
                GphWipeShardSet(shard, &points[j][i], &points[j + 1][i], &points[j][i + 1]);
                shard++;
                p = (f32 *) (shard + 1);
                GphWipeShardSet(shard, &points[j + 1][i], &points[j][i + 1], &points[j + 1][i + 1]);
            }
        }
        wipe->state++;
    case 1:
        time = wipe->step;
        if (gFieldPlayFramesThisTick && time < 60.0f) {
            left = 9;
            while (left != 0) {
                n = syRand() * (1.0f / 32768.0f) * (f32) SHARDS;
                shard = &gGphWipeShards[n];
                if (shard->flags & 1) {
                    shard->flags = 0;
                    left--;
                }
                if (left == 0) {
                    break;
                }
                if (n < 580) {
                    shard++;
                }
                if (shard->flags & 1) {
                    shard->flags = 0;
                    left--;
                } else {
                    if (n > 10) {
                        shard--;
                    }
                    if (shard->flags & 1) {
                        shard->flags = 0;
                        left--;
                    }
                }
            }
        }
        if (time >= 60.0f) {
            wipe->active = 0;
            FieldHeapFree(gGphWipeShards);
            gGphWipeShards = NULL;
            wipe->state = WIPE_DONE;
            return;
        }
    }
    v = gFieldWorkBuffer;
    shard = gGphWipeShards;
    for (j = 0; j < SHARDS; j++) {
        if (shard->flags == 0) {
            shard++;
            continue;
        }
        v[0].col = 0xFF000000;
        v[1].col = 0xFF000000;
        v[2].col = 0xFF000000;
        v[0].x = shard->corners[0].x;
        v[0].y = shard->corners[0].y;
        v[0].z = 0.75f;
        v[1].x = shard->corners[1].x;
        v[1].y = shard->corners[1].y;
        v[1].z = 0.75f;
        v[2].x = shard->corners[2].x;
        v[2].y = shard->corners[2].y;
        v[2].z = 0.75f;
        shard++;
        SLOT_AS_INT(njDrawPolygon)(v, 3, 0);
    }
}

void WipeDrawSlideFast(GphWipe *wipe) {
    NJS_POLYGON_VTX *p;
    f32 amount = wipe->step;
    f32 width = amount * 40.0f;
    s32 row = ((wipe->in << 1) & 2) + (wipe->dir & 1);
    f32 speed = gWipeSlideTable[row].speed;
    f32 base = gWipeSlideTable[row].x;
    f32 top = 0.0f;
    f32 left;

    p = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        wipe->state = WIPE_DONE;
    }
    if (amount != top) {
        left = base + (width * speed);
    } else {
        left = base;
    }
    p[0].col = 0;
    p[1].col = 0;
    p[2].col = 0;
    p[3].col = 0;
    p[0].x = left;
    p[0].y = top;
    p[0].z = 0.75f;
    p[1].x = left;
    p[1].y = top + 480.0f;
    p[1].z = 0.75f;
    p[2].x = left + 640.0f;
    p[2].y = top;
    p[2].z = 0.75f;
    p[3].x = left + 640.0f;
    p[3].y = top + 480.0f;
    p[3].z = 0.75f;
    SLOT_AS_INT(njDrawPolygon)(p, 4, 0);
}
