/* score 240. Two saved registers are exchanged. */
#include "common.h"

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) VuVec3;
typedef struct Wall {
    s32 kind;
    u8 pad4[4];
    u8 shape[0x14];
} Wall;
typedef struct Walls {
    s32 count;
    Wall walls[1];
} Walls;
extern Walls *mapBorderHitList;
extern s32 mapPolyHitFlags;

s32 MapBorderSlideWall(void *, VuVec3 *, VuVec3 *, f32);
s32 MapBorderSlideCircle(void *, VuVec3 *, VuVec3 *, f32);

s32 MapBorderSlide(VuVec3 *v, VuVec3 *pos, f32 r) {
    s32 n;
    s32 hits;
    s32 backs;
    s32 i;
    s32 hit;
    f32 lastx;
    f32 lastz;
    n = mapBorderHitList->count;
    if (n == 0) {
        return 0;
    }
    hits = 0;
    backs = 0;
    lastz = (lastx = 0.0f);
    for (i = 0; i < n; i++) {
        Wall *w = &mapBorderHitList->walls[i];
        switch (w->kind) {
            case 1:
                hit = MapBorderSlideWall(w->shape, v, pos, r);
                break;
            case 2:
                hit = MapBorderSlideCircle(w->shape, v, pos, r);
                break;
        }
        if (hit) {
            hits++;
            if (0.0f < ((lastx * v->x) + (lastz * v->z))) {
                backs++;
            }
            lastx = v->x;
            lastz = v->z;
        }
    }
    do {
    }
    while (0);
    hit = 0;
    if (hits > 0) {
        mapPolyHitFlags |= 2;
        hit = 1;
        if (backs >= 3) {
            v->x = 0.0f;
            v->z = 0.0f;
        }
    }
    return hit;
}
