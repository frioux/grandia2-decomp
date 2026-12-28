#include "common.h"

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
extern NearList *D_00238EEC;
extern Line *D_00238EF0;
extern u8 *D_0023A3D4;

void VecCopyCol(VuVec4 *, VuVec4 *);
void VecScale3Col(VuVec4 *, f32);
void VecAddCol(VuVec4 *, VuVec4 *, VuVec4 *);
s32 func_001DCD40(VuVec4 *, f32);
s32 func_001DC7C0(VuVec4 *, f32);
s32 func_001DE7B8(VuVec4 *, VuVec4 *, f32, Entry *);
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
    VecCopyCol(&from, pos);
    from.w = zero;
    VecCopyCol(&half, &down);
    VecScale3Col(&half, 0.5f);
    VecAddCol(&half, &half, pos);
    half.w = zero;
    VecCopyCol(&to, pos);
    VecAddCol(&to, &to, &down);
    to.w = one;
    VecCopyCol(&step, &down);
    step.w = zero;
    r = (*(f32 (**)(f32))0x101994)(down.x * down.x + down.y * down.y + down.z * down.z) * 0.5f + one;
    D_00238EE8 = (EntryList *)(D_0023A3D4 + 0x4000);
    D_00238EEC = (NearList *)(D_0023A3D4 + 0x14000);
    D_00238EF0 = (Line *)(D_0023A3D4 + 0x24000);
    D_00238EEC->count = 0;
    func_001DCD40(&half, r);
    D_00238EE8->count = 0;
    func_001DC7C0(&half, r);
    n = D_00238EE8->count;
    for (i = 0; i < n; i++) {
        Entry *t = &D_00238EE8->items[i];

        if (func_001DE7B8(&from, &step, 10.0f, t)) {
            f32 h = MapPolyHeightAt(&to, t);

            if (height <= h) {
                height = h;
            }
        }
    }
    return height;
}
