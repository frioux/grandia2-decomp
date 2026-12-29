/* score 1320. The position copy loads in another order and frame space differs. */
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

void *func_001DE580(Vec3 *v, Vec3 *pos, f32 r) {
    Vec3 cur;
    s32 hits = 0;
    s32 i = 0;
    void *floor = 0;
    f32 py = 0.0f;
    f32 pz = 0.0f;
    s32 n;
    f32 px = 0.0f;
    {
        f32 *d = &cur.x;
        f32 *s = &v->x;
        *(d++) = *(s++);
        *(d++) = *(s++);
        *d = *s;
    }
    n = gEvtAreaNearList->count;
    for (; i < n; i++) {
        void *p = gEvtAreaNearList->items[i];
        s32 hit = MapHtaHitArea(pos, &cur, p, r + 5.0f);
        if (hit != 0) {
            f32 x = cur.x;
            f32 y = cur.y;
            f32 z = cur.z;
            if (hit & 1) {
                floor = p;
            }
            mapPolyHitFlags |= hit;
            if ((((px * x) + (py * y)) + (pz * z)) > 0.0f) {
                hits++;
            }
            px = x;
            py = y;
            pz = z;
        }
    }
    if (hits >= 2) {
        v->x = 0.0f;
        do {
        }
        while (0);
        v->y = 0.0f;
        v->z = 0.0f;
        return 0;
    }
    v->x = cur.x;
    do {
        v->y = cur.y;
    }
    while (0);
    v->z = cur.z;
    return floor;
}
