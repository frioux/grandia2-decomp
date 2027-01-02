/* Parked: score 10. Everything matches but the holder of the first 0.0f: $f0 here, $f1 on the disc
 * (mtc1 and the mov.s to lastz).
 *
 * What gets there (the shape is solved): a holder t, lastz = t; lastx = t, so combine cannot fold
 * the constant into lastz and regmove turns the second copy into lastz; a dead later assignment
 * (t = x) so the compare's zero reads lastz; a dead one at the end (t = 0.0f) so cse keeps t.
 * Here t lives in one block and local-alloc gives it $f0 (global has a preference for $f1).
 *
 * All registers come out right when t is also the second product (t = lastz * z; lastx * x + t),
 * x = z = 0.0f are added at the end, and the first assignment is `do { t = 0.0f; } while (0);`
 * (the loop notes weigh t above z in global-alloc) - but then the note is a scheduling barrier and
 * `hits = 0` / `backs = 0` lands one instruction off (score 60; permuter 50). Without the do,
 * x/z/t come out in $f2/$f1/$f3 (score 50): t needs 8 weighted refs, or a live length <= 8.
 * `t = lastz * z; t += lastx * x;` puts holder, x and z right and only adds into $f1 (score 20).
 *
 * Also tried: 10^5 variants of statement order, compare spellings, do-blocks, reuse of t in the
 * updates; permuter 8 min from here (nothing below 10).
 * v++; v--; is a matching quirk: it allocates pos ($s4) after the walls' offset ($s3).
 */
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
    f32 t;
    f32 lastx;
    f32 lastz;
    n = mapBorderHitList->count;
    v++; /* matching quirk */
    v--;
    if (n == 0) {
        return 0;
    }
    hits = 0;
    backs = 0;
    t = 0.0f;
    lastz = t;
    lastx = t;
    t = x; /* dead, see above */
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
    t = 0.0f; /* dead, see above */
    return hit;
}
