/* Map collision: pushing a sphere out of the polygons it moved into. */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 kind;
    f32 v0[3];
    f32 e1[3];
    u8 unk1C[0x4];
    f32 e2y;
    u8 unk24[0x8];
    f32 ny;
    u8 unk30[0xC];
    s32 ground;
} Tri;

typedef struct {
    s32 count;
    Tri tris[1];
} Tris;

extern Tris *gMapPolyList;
extern s32 mapPolyHitFlags;
s32 MapPolyHitTest(f32 *, f32 *, f32, Tri *);
s32 MapPolyWallSlide(f32 *, f32 *, f32, Tri *);
f32 MapPolyHeightAt(f32 *, Tri *);
f32 MapPolyNearestVertexHeight(f32 *, Tri *);

/* Changes the move of something at pos for the triangles around it, and
 * returns the kind of the ground it ends on. */
s32 MapPolyResolve(f32 *vel, f32 *pos, f32 dy) {
    f32 t[4];
    s32 found2;
    Tri *items;
    Tri *it;
    s32 i;
    s32 found1;
    s32 ground1;
    s32 n;
    s32 ground2;
    f32 lim;
    f32 y0;
    f32 py;
    f32 h;
    f32 dh;
    f32 best;
    f32 top;
    f32 vy;

    n = gMapPolyList->count;
    t[0] = pos[0];
    t[1] = pos[1];
    t[2] = pos[2];
    lim = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
    if (lim < 50.1f) {
        lim = 50.1f;
    }
    y0 = pos[1];
    t[0] = pos[0] + vel[0];
    t[1] = y0 + vel[1];
    t[2] = pos[2] + vel[2];
    items = gMapPolyList->tris;
    for (i = 0; i < n; i++) {
        it = &items[i];
        if (__builtin_fabsf(it->ny) >= 0.6427876f) {
            it->kind = 0;
        } else {
            h = 0.0f;
            dh = it->e1[1];
            if (h < dh) {
                h = dh;
            }
            dh = it->e2y;
            if (h < dh) {
                h = dh;
            }
            dh = h + it->v0[1] - y0;
            if (dh <= 50.1f) {
                it->kind = 1;
            } else {
                it->kind = 2;
            }
        }
    }
    pos[1] += dy;
    for (i = 0; i < n; i++) {
        it = &items[i];
        if (it->kind == 2 && MapPolyHitTest(pos, vel, dy, it) && MapPolyWallSlide(pos, vel, dy, it)) {
            mapPolyHitFlags |= 2;
        }
    }
    found1 = 0;
    found2 = 0;
    ground1 = 0;
    ground2 = 0;
    py = pos[1] - dy;
    pos[1] = py;
    t[1] -= dy;
    vy = vel[1];
    top = py;
    best = py;
    for (i = 0; i < n; i++) {
        it = &items[i];
        if (it->kind == 2) {
            continue;
        }
        if (!MapPolyHitTest(pos, vel, 1.0f, it)) {
            continue;
        }
        h = MapPolyHeightAt(t, it);
        dh = h - py;
        if (__builtin_fabsf(dh) < 0.01f && !found1) {
            best = h;
            found1 = 1;
            ground1 = it->ground;
        } else {
            if (0.0f < dh) {
                if (h < best) {
                    continue;
                }
                if (dh <= lim) {
                    best = h;
                    found1 = 1;
                    ground1 = it->ground;
                    continue;
                } else if (MapPolyNearestVertexHeight(t, it) - py <= lim) {
                    best = h;
                    found1 = 1;
                    ground1 = it->ground;
                    continue;
                }
            }
            if (vy < dh && h < top) {
                ground2 = it->ground;
                found2 = 1;
                top = h;
            }
        }
    }
    if (found1) {
        vel[1] = best - py;
        mapPolyHitFlags |= 1;
        return ground1;
    }
    if (found2) {
        vel[1] = top - py;
        mapPolyHitFlags |= 1;
        return ground2;
    }
    return 0;
}
