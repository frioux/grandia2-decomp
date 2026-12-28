/* score 1565. The position copy loads in another order and frame space differs. */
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
extern s32 D_00239E88;

s32 func_001DF7C8(Vec3 *, Vec3 *, void *, f32);

/* Moves v from pos against the listed polygons; gives up when it is turned
 * back more than once, else returns the floor it met. */
void *func_001DE580(Vec3 *v, Vec3 *pos, f32 r) {
    Vec3 cur;
    s32 hits = 0;
    s32 i = 0;
    void *floor = 0;
    f32 px = 0.0f, py = 0.0f, pz = 0.0f;
    s32 n;

    {
        f32 *d = &cur.x;
        f32 *s = &v->x;

        *d++ = *s++;
        *d++ = *s++;
        *d = *s;
    }
    n = D_00238EF0->count;
    for (; i < n; i++) {
        void *p = D_00238EF0->items[i];
        s32 hit = func_001DF7C8(pos, &cur, p, r + 5.0f);

        if (hit != 0) {
            f32 x = cur.x;
            f32 y = cur.y;
            f32 z = cur.z;

            if (hit & 1) {
                floor = p;
            }
            D_00239E88 |= hit;
            if (px * x + py * y + pz * z > 0.0f) {
                hits++;
            }
            px = x;
            py = y;
            pz = z;
        }
    }
    if (hits >= 2) {
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        return 0;
    }
    v->x = cur.x;
    v->y = cur.y;
    v->z = cur.z;
    return floor;
}
