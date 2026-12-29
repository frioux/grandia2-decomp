#include "common.h"
#include "slots.h"

typedef struct VuVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) VuVec4;

typedef struct Entry {
    s32 w[16];
} Entry;

typedef struct EntryList {
    s32 count;
    Entry items[1];
} EntryList;

typedef struct NearList {
    s32 count;
} NearList;

typedef struct Line {
    s32 count;
} Line;

extern EntryList *gMapPolyList;
extern NearList *mapBorderHitList;
extern Line *gEvtAreaNearList;
extern u8 *gFieldWorkBuffer;

void VecCopyColl(VuVec4 *, VuVec4 *);
void VecScale3Coll(VuVec4 *, f32);
void VecAddColl(VuVec4 *, VuVec4 *, VuVec4 *);
s32 MapWallSlide(VuVec4 *, f32);
s32 MapCollCellAt(VuVec4 *, f32);
s32 MapPolyHitTest(VuVec4 *, VuVec4 *, f32, Entry *);
f32 MapPolyHeightAt(VuVec4 *, Entry *);

/* The height of the floor under a place. */
f32 MapPolyGroundHeight(VuVec4 *pos) {
    VuVec4 half, from, to, step, down;
    f32 height = -32768.0f;
    f32 one = 1.0f;
    f32 r, zero;
    s32 i, n;

    if (18000.0f < __builtin_fabsf(pos->x)) {
        return 0.0f;
    }
    if (18000.0f < __builtin_fabsf(pos->y)) {
        return 0.0f;
    }
    if (18000.0f < __builtin_fabsf(pos->z)) {
        return 0.0f;
    }
    zero = 0.0f;
    down.w = zero;
    down.z = zero;
    down.x = zero;
    down.y = -50.0f;
    VecCopyColl(&from, pos);
    from.w = zero;
    VecCopyColl(&half, &down);
    VecScale3Coll(&half, 0.5f);
    VecAddColl(&half, &half, pos);
    half.w = zero;
    VecCopyColl(&to, pos);
    VecAddColl(&to, &to, &down);
    to.w = one;
    VecCopyColl(&step, &down);
    step.w = zero;
    r = sqrtf(down.x * down.x + down.y * down.y + down.z * down.z) * 0.5f + one;
    gMapPolyList = (EntryList *)(gFieldWorkBuffer + 0x4000);
    mapBorderHitList = (NearList *)(gFieldWorkBuffer + 0x14000);
    gEvtAreaNearList = (Line *)(gFieldWorkBuffer + 0x24000);
    mapBorderHitList->count = 0;
    MapWallSlide(&half, r);
    gMapPolyList->count = 0;
    MapCollCellAt(&half, r);
    n = gMapPolyList->count;
    for (i = 0; i < n; i++) {
        Entry *t = &gMapPolyList->items[i];

        if (MapPolyHitTest(&from, &step, 10.0f, t)) {
            f32 h = MapPolyHeightAt(&to, t);

            if (height <= h) {
                height = h;
            }
        }
    }
    return height;
}
