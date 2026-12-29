/* score 30. The offset of the list is added at another place. */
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

extern EntryList *D_00238EE8;
extern u8 *gFieldWorkBuffer;
extern s32 D_00239E84;
extern s32 mapPolyHitFlags;

void func_001DBCC0(VuVec4 *, VuVec4 *);
void func_001DBC90(VuVec4 *, f32);
void func_001DBBD0(VuVec4 *, VuVec4 *, VuVec4 *);
s32 func_001DC7C0(VuVec4 *, f32);
s32 MapPolyHitTest(VuVec4 *, VuVec4 *, f32, Entry *);
f32 MapPolyHeightAt(VuVec4 *, Entry *);

static inline void Take(EntryList *list) {
    list->count = 0;
    D_00238EE8 = list;
}

#define ABS(x) __builtin_fabsf(x)

/* Fits a move by v from pos to the floor under it. */
s32 func_001DDB48(VuVec4 *pos, VuVec4 *v) {
    VuVec4 half, from, to, step;
    s32 i, n;
    s32 unused[8]; /* the frame has room for it */

    sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (18000.0f < ABS(pos->x) || 18000.0f < ABS(pos->y) || 18000.0f < ABS(pos->z)) {
        v->x = 0.0f - from.x;
        v->y = 0.0f - from.y;
        v->z = 0.0f - from.z;
        return 0;
    }
    func_001DBCC0(&from, pos);
    from.w = 0.0f;
    func_001DBCC0(&half, v);
    func_001DBC90(&half, 0.5f);
    func_001DBBD0(&half, &half, pos);
    half.w = 0.0f;
    func_001DBCC0(&to, pos);
    func_001DBBD0(&to, &to, v);
    to.w = 1.0f;
    func_001DBCC0(&step, v);
    step.w = 0.0f;
    D_00238EE8 = (EntryList *)(gFieldWorkBuffer + 0x4000);
    *(volatile s32 *)D_00238EE8 = 0;
    func_001DC7C0(&half, 100.0f);
    mapPolyHitFlags = 0;
    if (D_00239E84 & 1) {
        n = D_00238EE8->count;
        for (i = 0; i < n; i++) {
            Entry *t = &D_00238EE8->items[i];

            if (MapPolyHitTest(&from, &step, 10.0f, t)) {
                f32 h = MapPolyHeightAt(&to, t);

                if (ABS(h - to.y) < 0.01f) {
                    v->y = 0.0f;
                } else {
                    v->y = h - from.y;
                }
                return;
            }
        }
        v->y = 0.0f - from.y;
    }
}
