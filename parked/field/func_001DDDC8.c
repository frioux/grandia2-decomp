/* score 270. Two saved registers are exchanged. */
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

extern Walls *D_00238EEC;
extern s32 D_00239E88;

s32 func_001DF380(void *, VuVec3 *, VuVec3 *, f32);
s32 func_001DF568(void *, VuVec3 *, VuVec3 *, f32);

/* Keeps a circle moving by v from pos out of the walls. A circle caught
 * between three that each turn it back stops. */
s32 func_001DDDC8(VuVec3 *v, VuVec3 *pos, f32 r) {
    s32 n, hits, backs, i, hit;
    f32 lastx, lastz;

    n = D_00238EEC->count;
    if (n == 0) {
        return 0;
    }
    hits = 0;
    backs = 0;
    lastz = lastx = 0.0f;
    for (i = 0; i < n; i++) {
        Wall *w = &D_00238EEC->walls[i];

        switch (w->kind) {
        case 1:
            hit = func_001DF380(w->shape, v, pos, r);
            break;
        case 2:
            hit = func_001DF568(w->shape, v, pos, r);
            break;
        }
        if (hit) {
            hits++;
            if (0.0f < lastx * v->x + lastz * v->z) {
                backs++;
            }
            lastx = v->x;
            lastz = v->z;
        }
    }
    hit = 0;
    if (hits > 0) {
        D_00239E88 |= 2;
        hit = 1;
        if (backs >= 3) {
            v->x = 0.0f;
            v->z = 0.0f;
        }
    }
    return hit;
}
