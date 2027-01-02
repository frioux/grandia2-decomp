/* The map's borders: keeping a moving circle out of the walls. */
#include "common.h"
#include "field_mapwall.h"

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) VuVec3;

extern s32 mapPolyHitFlags;

s32 MapBorderSlideWall(MapBorderSide *, VuVec3 *, VuVec3 *, f32);
s32 MapBorderSlideCircle(MapWallCircle *, VuVec3 *, VuVec3 *, f32);

/* Keeps a circle of radius r moving by v from pos out of the walls near the move. Stops it
 * when three or more of the pushes leave it heading the way the one before did. */
s32 MapBorderSlide(VuVec3 *v, VuVec3 *pos, f32 r) {
    s32 n;
    s32 hits;
    s32 same;
    s32 i;
    s32 hit;
    f32 x, z;
    f32 lastx, lastz;

    n = mapBorderHitList->count;
    if (n == 0) {
        return 0;
    }
    /* the size of the move, which nothing uses. That there is an unused float test here is certain
     * (its 0.0f is what the compiler keeps for lastx and lastz); that it is this one is a guess. */
    x = v->x;
    z = v->z;
    if (x < 0.0f) {
        x = -x;
    }
    if (z < 0.0f) {
        z = -z;
    }
    hits = 0;
    same = 0;
    lastx = lastz = 0.0f;
    for (i = 0; i < n; i++) {
        MapBorderHit *wall = &mapBorderHitList->items[i];

        switch (wall->kind) {
        case MAP_WALL_CHAIN:
            hit = MapBorderSlideWall(&wall->shape.side, v, pos, r);
            break;
        case MAP_WALL_CIRCLE:
            hit = MapBorderSlideCircle(&wall->shape.circle, v, pos, r);
            break;
        }
        if (hit) {
            hits++;
            x = v->x;
            z = v->z;
            if (lastx * x + lastz * z > 0.0f) {
                same++;
            }
            lastx = x;
            lastz = z;
        }
    }

    hit = 0;
    if (hits > 0) {
        mapPolyHitFlags |= 2;
        hit = 1;
        if (same >= 3) {
            v->x = 0.0f;
            v->z = 0.0f;
        }
    }
    return hit;
}
