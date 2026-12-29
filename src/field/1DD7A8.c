#include "common.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;
extern u8 *gFieldWorkBuffer;
extern s32 *gMapPolyList;
extern s32 *mapBorderHitList;
extern s32 *gEvtAreaNearList;
extern s32 gMapSphereHitMask;
extern s32 mapPolyHitFlags;
extern s32 gMapCollFlags;

s32 VecCopyColl(Vec4 *, f32 *);
s32 VecScale3Coll(Vec4 *, f32);
s32 VecAddColl(Vec4 *, Vec4 *, f32 *);
s32 MapWallSlide(Vec4 *, f32);
s32 MapCollCellAt(Vec4 *, f32);
s32 EvtAreaGatherNear(Vec4 *, f32);
s32 MapPolyDebugDraw(Vec4 *, f32, Vec4 *, Vec4 *, f32);
void *MapCollSlideChrs(Vec4 *, Vec4 *, f32);
s32 MapBorderSlide(Vec4 *, Vec4 *, f32);
void *MapCollSlideHtas(Vec4 *, Vec4 *, f32);
void *MapPolyResolve(Vec4 *, Vec4 *, f32);

void *MapCollMove(f32 *pos, f32 *move, f32 r) {
    Vec4 mid;
    Vec4 from;
    Vec4 to;
    Vec4 step;
    s32 count;
    s32 done;
    void *ground;
    void *v;
    f32 y;
    f32 reach;
    f32 *p;
    f32 sx;
    f32 sy;
    f32 sz;
    Vec4 unused[2];

    ground = 0;
    mapPolyHitFlags = 0;
    if (((__builtin_fabsf(pos[0]) > 18000.0f) || (__builtin_fabsf(pos[1]) > 18000.0f)) || (__builtin_fabsf(pos[2]) > 18000.0f)) {
        return 0;
    }
    VecCopyColl(&from, pos);
    from.w = 0;
    VecCopyColl(&mid, move);
    VecScale3Coll(&mid, 0.5f);
    VecAddColl(&mid, &mid, pos);
    mid.w = 0;
    VecCopyColl(&to, pos);
    VecAddColl(&to, &to, move);
    to.w = 1.0f;
    VecCopyColl(&step, move);
    step.w = 0;
    p = move;
    sx = *p++;
    sy = *p++;
    sz = *p;
    reach = sqrtf(sx * sx + sy * sy + sz * sz) * 0.5f + r;
    gMapPolyList = (s32 *) (gFieldWorkBuffer + 0x4000);
    mapBorderHitList = (s32 *) (gFieldWorkBuffer + 0x14000);
    gEvtAreaNearList = (s32 *) (gFieldWorkBuffer + 0x24000);
    *mapBorderHitList = 0;
    MapWallSlide(&mid, reach);
    *gMapPolyList = 0;
    MapCollCellAt(&mid, reach);
    *gEvtAreaNearList = 0;
    EvtAreaGatherNear(&mid, reach);
    mapPolyHitFlags = 0;
    if (gMapCollFlags != 0) {
        MapPolyDebugDraw(&mid, reach, &from, &to, r);
    }
    /* matching quirk: the resets are a block of their own */
    do {
        done = 0;
        count = 0;
    } while (0);
    if (gMapSphereHitMask & 4) {
        count = MapCollSlideChrs(&step, &from, r) != 0;
    }
    if ((gMapSphereHitMask & 2) && MapBorderSlide(&step, &from, r)) {
        count++;
    }
    if (gMapSphereHitMask & 1) {
        v = MapCollSlideHtas(&step, &from, r);
        if (v != 0) {
            y = step.y;
            ground = v;
            done = 1;
            count++;
        }
        if (gMapSphereHitMask & 1) {
            v = MapPolyResolve(&step, &from, r);
            if (v != 0) {
                if (done == 1 && step.y < y) {
                    step.y = y;
                } else {
                    ground = v;
                }
            }
        }
    }
    if (gMapSphereHitMask & 2) {
        MapBorderSlide(&step, &from, r);
    }
    p = move;
    sx = *p++;
    sy = *p++;
    sz = *p;
    if (count >= 2 && sqrtf(sx * sx + sz * sz) < 1.0f) {
        p = move;
        *p++ = 0;
        *p++ = 0;
        *p = 0;
        return ground;
    }
    p = move;
    *p++ = step.x;
    *p++ = step.y;
    *p = step.z;
    return ground;
}
