/*
 * Screen wipes between scenes: slides, bars and the shattering screen.
 */

#include "common.h"
#include "slots.h"

#define JITTER (syRand() * (1.0f / 32768.0f) * 20.0f - 10.0f)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} WipeVert;

/* the wipe in progress */
typedef struct GphWipe {
    s8 active;
    s8 type;
    u8 dir;
    s8 mode;
    s8 state;
    s8 step;
} GphWipe;

typedef struct  {
    f32 scale;
    f32 y;
} S23B2D8;

typedef struct  {
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
} S23B2F8;

typedef void (*Draw)(WipeVert *, s32, s32);

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22A258_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
} S22A258_arg1;

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    s32 flags;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} Shard;

extern GphWipe gphWipe;
extern s8 gFieldPlayFramesThisTick;
extern void NoteLogAdd(s32, s32);
extern S23B2D8 gWipeSlideTable[];
extern void *gFieldWorkBuffer;
extern S23B2F8 gWipeDiagonalTable[];
extern Shard *gGphWipeShards;
extern Point (*gGphWipeShatterPoints)[21];
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);

void WipeDrawSlide(GphWipe *obj);
void WipeDrawDiagonal(GphWipe *gauge);
void WipeDrawBars(GphWipe *gauge);
void WipeDrawSides(GphWipe *gauge);
void WipeDrawSlideFast(GphWipe *obj);

void GphWipeStart(s8 arg0, s8 arg1, s8 arg2) {
    gphWipe.active = 1;
    gphWipe.type = arg0;
    gphWipe.dir = arg1;
    gphWipe.mode = arg2;
    gphWipe.step = 0;
    gphWipe.state = 0;
}

void GphWipeStop(void) {
    gphWipe.active = 0;
    gphWipe.type = 0;
    gphWipe.dir = 0;
    gphWipe.mode = 0;
    gphWipe.step = 0;
    gphWipe.state = 0;
}

u8 *WipeGet(void) {
    return (u8 *)&gphWipe;
}

void WipeUpdate(void) {
    s32 state;

    if (gphWipe.active == 0) {
        return;
    }
    state = gphWipe.type;
    if ((u32)state >= 7) {
        NoteLogAdd(0x90000, 0);
        gphWipe.active = 0;
        return;
    }
    switch (state) {
    case 1:
        WipeDrawDiagonal(&gphWipe);
        break;
    case 2:
        WipeDrawBars(&gphWipe);
        break;
    case 4:
        WipeDrawSides(&gphWipe);
        break;
    case 0:
    case 5:
        WipeDrawSlide(&gphWipe);
        break;
    case 6:
        WipeDrawSlideFast(&gphWipe);
        break;
    }
    if (gFieldPlayFramesThisTick != 0 && gphWipe.state != 2) {
        gphWipe.step++;
    }
}

void WipeDrawSlide(GphWipe *obj) {
    WipeVert *p;
    f32 amount = obj->step;
    f32 width = amount * 20.0f;
    s32 row = ((obj->mode << 1) & 2) + (obj->dir & 1);
    f32 scale = gWipeSlideTable[row].scale;
    f32 base = gWipeSlideTable[row].y;
    f32 top = 0.0f;
    f32 left;

    p = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        obj->state = 2;
    }
    if (amount != top) {
        left = base + (width * scale);
    } else {
        left = base;
    }
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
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
    ((void (*)(WipeVert *, s32, s32)) (*((s32 *) 0x1005E4)))(p, 4, 0);
}

void WipeDrawDiagonal(GphWipe *gauge) {
    WipeVert *v;
    f32 amount = gauge->step;
    f32 width = amount * 20.0f;
    s32 row = ((gauge->mode * 4) & 4) + (gauge->dir & 3);
    f32 sx = gWipeDiagonalTable[row].x;
    f32 sy = gWipeDiagonalTable[row].y;
    f32 bx = gWipeDiagonalTable[row].dx;
    f32 by = gWipeDiagonalTable[row].dy;
    f32 left = 0.0f;
    f32 top;
    f32 bottom;
    top = left;
    v = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        gauge->state = 2;
    }
    if (amount == top) {
        left = bx;
        top = by;
    } else {
        left = bx + (width * sx);
        top = by + ((width * sy) * 0.75f);
    }
    v[0].color = 0;
    v[1].color = 0;
    bottom = top + 480.0f;
    v[2].color = 0;
    v[3].color = 0;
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
    ((void (*)(WipeVert *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
}

inline static void StripY(WipeVert *v, f32 y, Draw *draw) {
    v[0].color = 0;
    v[1].color = 0;
    v[2].color = 0;
    v[3].color = 0;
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
    ((void (*)(WipeVert *, s32, s32)) *(s32 *) draw)(v, 4, 0);
}

void WipeDrawBars(GphWipe *gauge) {
    WipeVert *v;
    f32 amount = gauge->step;
    f32 width = amount * 20.0f;
    s32 kind = gauge->mode;
    f32 dir;
    f32 y0;
    f32 y1;
    f32 top;
    f32 bottom;

    v = gFieldWorkBuffer;
    if (240.0f <= width) {
        width = 240.0f;
        gauge->state = 2;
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
    {
        Draw *draw = (Draw *) 0x1005E4;
        StripY(v, top, draw);
        StripY(v, bottom, draw);
    }
}

inline static void StripX(WipeVert *v, f32 x, s32 color, Draw *draw) {
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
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
    ((void (*)(WipeVert *, s32, s32)) *(s32 *) draw)(v, 4, 1);
}

void WipeDrawSides(GphWipe *gauge) {
    WipeVert *v;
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
    amount = gauge->step;
    kind = gauge->mode;
    width = amount * 20.0f;
    v = gFieldWorkBuffer;
    if (320.0f <= width) {
        width = 320.0f;
        gauge->state = 2;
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
    {
        Draw *draw = (Draw *) 0x1005E4;
        StripX(v, left, color, draw);
        StripX(v, right, color, draw);
    }
}

void GphWipeShardSet(S22A258_arg0 *arg0, S22A258_arg1 *arg1, S22A258_arg1 *arg2, S22A258_arg1 *arg3) {
    arg0->unk0 = 1;
    arg0->unk4 = (f32) arg1->unk0;
    arg0->unk8 = arg1->unk4;
    arg0->unkC = (f32) arg2->unk0;
    arg0->unk10 = arg2->unk4;
    arg0->unk14 = (f32) arg3->unk0;
    arg0->unk18 = arg3->unk4;
}

/* breaks the screen into shards that disappear at random */
void GphWipeShatterDraw(GphWipe *wipe) {
    f32 *p;
    Shard *shard;
    WipeVert *v;
    Point(*points)[21];
    f32 x, y;
    f32 time;
    s32 i, j, n;
    s32 left;

    switch (wipe->state) {
    case 0:
        gGphWipeShatterPoints = (Point(*)[21]) gFieldWorkBuffer;
        p = (f32 *) gFieldWorkBuffer;
        y = 0.0f;
        *p++ = 0.0f;
        *p++ = y;
        for (j = 1; j < 20; j++) {
            x = j * 32.0f + JITTER;
            *p++ = x;
            *p++ = y;
        }
        *p++ = 640.0f;
        *p++ = 0.0f;
        for (j = 1; j < 15; j++) {
            *p++ = 0.0f;
            *p++ = j * 32.0f;
            for (i = 1; i < 20; i++) {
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
        for (j = 1; j < 20; j++) {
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
        p = (f32 *) gGphWipeShards;
        for (j = 0; j < 15; j++) {
            for (i = 0; i < 20; i++) {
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
                n = syRand() * (1.0f / 32768.0f) * 600.0f;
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
            wipe->state = 2;
            return;
        }
    }
    v = gFieldWorkBuffer;
    shard = gGphWipeShards;
    for (j = 0; j < 600; j++) {
        if (shard->flags == 0) {
            shard++;
            continue;
        }
        v[0].color = 0xFF000000;
        v[1].color = 0xFF000000;
        v[2].color = 0xFF000000;
        v[0].x = shard->x0;
        v[0].y = shard->y0;
        v[0].z = 0.75f;
        v[1].x = shard->x1;
        v[1].y = shard->y1;
        v[1].z = 0.75f;
        v[2].x = shard->x2;
        v[2].y = shard->y2;
        v[2].z = 0.75f;
        shard++;
        (*(void (**)(WipeVert *, s32, s32)) njDrawPolygonSlot)(v, 3, 0);
    }
}

void WipeDrawSlideFast(GphWipe *obj) {
    WipeVert *p;
    f32 amount = obj->step;
    f32 width = amount * 40.0f;
    s32 row = ((obj->mode << 1) & 2) + (obj->dir & 1);
    f32 scale = gWipeSlideTable[row].scale;
    f32 base = gWipeSlideTable[row].y;
    f32 top = 0.0f;
    f32 left;
    f32 right;
    f32 bottom;

    p = gFieldWorkBuffer;
    if (640.0f <= width) {
        width = 640.0f;
        obj->state = 2;
    }
    if (amount != top) {
        left = base + (width * scale);
    } else {
        left = base;
    }
    bottom = top + 480.0f;
    right = left + 640.0f;
    p[0].color = 0;
    p[1].color = 0;
    p[2].color = 0;
    p[3].color = 0;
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
    ((void (*)(WipeVert *, s32, s32)) (*((s32 *) 0x1005E4)))(p, 4, 0);
}
