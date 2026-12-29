#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct PolyList {
    s32 count;
    void *items[1];
} PolyList;
extern PolyList *gEvtAreaNearList;
extern s32 mapPolyHitFlags;

s32 MapHtaHitArea(Vec3 *, Vec3 *, void *, f32);

void *MapCollSlideHtas(f32 *v, Vec3 *pos, f32 r) {
    Vec3 cur;
    s32 hits, i, n, hit;
    void *floor, *poly;
    f32 px, py, pz, x, y, z;
    f32 *p, *q;

    q = v;
    p = &cur.x;
    *p++ = *q++;
    *p++ = *q++;
    *p = *q;
    hits = 0;
    floor = 0;
    py = 0.0f;
    pz = 0.0f;
    px = 0.0f;
    n = gEvtAreaNearList->count;
    for (i = 0; i < n; i++) {
        poly = gEvtAreaNearList->items[i];
        hit = MapHtaHitArea(pos, &cur, poly, r + 5.0f);
        if (hit != 0) {
            x = cur.x;
            y = cur.y;
            z = cur.z;
            if (hit & 1) {
                floor = poly;
            }
            mapPolyHitFlags |= hit;
            if (px * x + py * y + pz * z > 0.0f) {
                hits++;
            }
            px = x;
            py = y;
            pz = z;
        }
    }
    if (hits >= 2) {
        p = v;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        return 0;
    }
    p = v;
    q = &cur.x;
    *p++ = *q++;
    *p++ = *q++;
    *p = *q;
    return floor;
}
