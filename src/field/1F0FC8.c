#include "common.h"
#include "field_occ.h"
#include "field_gph.h"

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad30[2];
    u16 drawFlags;
    u8 pad34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 pad2E[4];
    u16 drawFlags;
    void *parts;
    u8 pad38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct VuVec3;
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct VuVec3;
struct GphModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
void OccPartCollapseForwardStart(s16 *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

#include "field_occ.h"

void ChrObjGetPositionOccOp(GphPart *, VuVec3 *);
void OccPartCollapseForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccPartCollapse *a = (( OccPartCollapse *)((u8 *)(obj) + 0x20));
    VuVec3 v;
    GphModel *m;
    s32 i;
    s32 j;
    GphPart *o;

    obj->timer = a->time;
    if (a->expand == 0) {
        a->frame = 0;
    } else {
        a->frame = a->time;
    }
    m = FldObjGet(a->id);
    i = a->last - a->first;
    if (m == 0 || i >= 12) {
        OccEnd(obj);
        return;
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        o = ChrModelFindPart(m, i);
        if (o == ((void *)0)) {
            OccEnd(obj);
            return;
        }
        ChrObjGetPositionOccOp(o, &v);
        a->pos[j][0] = v.x;
        a->pos[j][1] = v.y;
        a->pos[j][2] = v.z;
    }
}
