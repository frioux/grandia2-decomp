#include "common.h"
#include "field_gph.h"
#pragma cc 991111-01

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

struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct GphModel *FldObjGet(s32);
f32 OccEase(s32, f32);
void OccPartCollapseForward(u8 *);
f32 OccRandSpread(f32);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct OccPartCollapse {
    u8 id;
    u8 first;
    u8 last;
    u8 ease;
    u8 expand;
    u8 time;
    u8 backTime;
    u8 jitter[3];
    u8 padA;
    u8 frame;
    s16 pos[12][3];
} OccPartCollapse;

void ChrObjSetPositionOccOp(GphPart *, f32 *);
void OccPartCollapseForward(u8 *arg0) {
    OccPartCollapse *a = (( OccPartCollapse *)((u8 *)(arg0) + 0x20));
    f32 v[3];
    GphModel *m;
    s32 st;
    s32 i;
    s32 j;
    s32 k;
    f32 f;
    GphPart *o;

    m = FldObjGet(a->id);
    if (a->expand == 0) {
        st = ++a->frame >= a->time;
    } else {
        st = 2;
        if (--a->frame != 0) {
            st = 0;
        }
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        switch (st) {
        case 0:
            f = 1.0f - OccEase(a->ease, (f32)a->frame / (f32)a->time);
            v[0] = a->pos[j][0] * f;
            v[1] = a->pos[j][1] * f;
            v[2] = a->pos[j][2] * f;
            break;
        case 1:
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            break;
        case 2:
            v[0] = a->pos[j][0];
            v[1] = a->pos[j][1];
            v[2] = a->pos[j][2];
            break;
        }
        for (k = 0; k < 3; k++) {
            if (a->jitter[k] != 0) {
                v[k] += OccRandSpread(a->jitter[k]);
            }
        }
        ChrObjSetPositionOccOp(ChrModelFindPart(m, i), v);
    }
}
