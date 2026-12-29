/* score 80. Open: the first 0.0f is in $f1 on the disc (x's $f3 here) and goes to lastz first, then
 * lastx; and pos ($s4) must be allocated after the walls' offset ($s3): a last
 * `if (v || pos) return hit; else return hit;` does that (35). */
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
    f32 x, z;
    f32 lastx;
    f32 lastz;
    n = mapBorderHitList->count;
    if (n == 0) {
        return 0;
    }
    x = 0.0f;
    hits = 0;
    backs = 0;
    lastx = x;
    lastz = lastx;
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
            x = v->x;
            z = v->z;
            if (0.0f < lastx * x + lastz * z) {
                backs++;
            }
            lastx = x;
            lastz = z;
        }
    }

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
