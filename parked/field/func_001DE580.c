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
extern PolyList *D_00238EF0;
extern s32 mapPolyHitFlags;

s32 MapHtaHitArea(Vec3 *, Vec3 *, void *, f32);

void *func_001DE580(Vec3 *v, Vec3 *pos, f32 r) {
    Vec3 cur;
    f32 *p;
    s32 hits = 0;
    s32 i = 0;
    void *floor = 0;
    f32 py = 0.0f;
    f32 pz = 0.0f;
    s32 n;
    f32 px = 0.0f;
    {
        f32 *s = &v->x;
        cur.x = *s++;
        cur.y = *s++;
        cur.z = *s;
    }
    n = D_00238EF0->count;
    for (; i < n; i++) {
        void *poly = D_00238EF0->items[i];
        s32 hit = MapHtaHitArea(pos, &cur, poly, r + 5.0f);
        if (hit != 0) {
            f32 x = cur.x;
            f32 y = cur.y;
            f32 z = cur.z;
            if (hit & 1) {
                floor = poly;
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
        p = &v->x;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        return 0;
    }
    p = &v->x;
    *p++ = cur.x;
    *p++ = cur.y;
    *p = cur.z;
    return floor;
}
