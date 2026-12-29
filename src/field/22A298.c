#include "common.h"
#include "slots.h"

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} WipeVert;

typedef struct {
    s8 active;
    u8 pad1[2];
    s8 kind;
    s8 state;
    s8 time;
} Wipe;

extern s8 gFieldPlayFramesThisTick;
extern WipeVert *gFieldWorkBuffer;
extern Shard *gGphWipeShards;
extern Point (*gGphWipeShatterPoints)[21];
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern void GphWipeShardSet(Shard *, Point *, Point *, Point *);

#define JITTER (syRand() * (1.0f / 32768.0f) * 20.0f - 10.0f)

/* breaks the screen into shards that disappear at random */
void GphWipeShatterDraw(Wipe *wipe) {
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
        time = wipe->time;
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
