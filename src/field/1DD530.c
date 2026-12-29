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

extern EntryList *D_00238EE8;
extern NearList *mapBorderHitList;
extern Line *D_00238EF0;
extern u8 *gFieldWorkBuffer;

void func_001DBCC0(VuVec4 *, VuVec4 *);
void func_001DBC90(VuVec4 *, f32);
void func_001DBBD0(VuVec4 *, VuVec4 *, VuVec4 *);
s32 func_001DCD40(VuVec4 *, f32);
s32 func_001DC7C0(VuVec4 *, f32);
s32 MapPolyHitTest(VuVec4 *, VuVec4 *, f32, Entry *);
f32 MapPolyHeightAt(VuVec4 *, Entry *);

/* The height of the floor under a place. */
f32 func_001DD530(VuVec4 *pos) {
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
    func_001DBCC0(&from, pos);
    from.w = zero;
    func_001DBCC0(&half, &down);
    func_001DBC90(&half, 0.5f);
    func_001DBBD0(&half, &half, pos);
    half.w = zero;
    func_001DBCC0(&to, pos);
    func_001DBBD0(&to, &to, &down);
    to.w = one;
    func_001DBCC0(&step, &down);
    step.w = zero;
    r = sqrtf(down.x * down.x + down.y * down.y + down.z * down.z) * 0.5f + one;
    D_00238EE8 = (EntryList *)(gFieldWorkBuffer + 0x4000);
    mapBorderHitList = (NearList *)(gFieldWorkBuffer + 0x14000);
    D_00238EF0 = (Line *)(gFieldWorkBuffer + 0x24000);
    mapBorderHitList->count = 0;
    func_001DCD40(&half, r);
    D_00238EE8->count = 0;
    func_001DC7C0(&half, r);
    n = D_00238EE8->count;
    for (i = 0; i < n; i++) {
        Entry *t = &D_00238EE8->items[i];

        if (MapPolyHitTest(&from, &step, 10.0f, t)) {
            f32 h = MapPolyHeightAt(&to, t);

            if (height <= h) {
                height = h;
            }
        }
    }
    return height;
}
