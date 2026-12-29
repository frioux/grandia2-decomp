/* Parked: score 25. The first 0.0f is in $f1 on the disc (x's $f3 here) and goes to lastz first,
 * then lastx, and the loop's 0.0f comes from lastz. A variable that is also the second product
 * (t = lastz * z) and is mentioned once more after it gets $f1, but cse then folds the first copy or
 * lastx leads (3360 combinations of the copies, products and last statements tried).
 * v++; v--; is a matching quirk: it allocates pos ($s4) after the walls' offset ($s3).
 *
 * 2026-12-29: the disc's init is mtc1 zero,$f1 (a const holder that is NOT the loop x, which
 * gets $f3), then mov.s $f21,$f1 (lastz = holder), mov.s $f22,$f21 in the blez delay slot
 * (lastx = lastz), mov.s $f23,$f21 (the compare zero, copied from lastz). Every lastz-first
 * chain (x = 0.0f; lastz = x; ...) folds: the holder's def is redirected into lastz (mtc1
 * zero,$f21, one instruction short, score 270; levers tried 2988 rewrites, none better than 25).
 * A second, DEAD use of the holder between its def and the lastz copy blocks the fold
 * (x = 0.0f; z = 0.0f; lastz = x; ... keeps 400 bytes, score 195) - the dead copy is removed
 * only after regmove - but then cse keeps the holder canonical: the second copy and the
 * compare-zero copy read the holder instead of lastz, and lastx/lastz land in $f21/$f22
 * swapped (B-shape plus the dead copy, lastx = x first, is score 175). What is still missing:
 * a way to keep the holder un-folded AND make cse hand the canonical to lastz after the first
 * copy, as the disc does. */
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
    v++; /* matching quirk */
    v--;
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
