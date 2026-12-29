/* Occasion handler: moving a pair of parts. Alone: it was built without the first scheduling pass. */
#pragma nosched
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 unk30[0x2];
    u16 drawFlags;
    u8 unk34[0x2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 unk2E[0x4];
    u16 drawFlags;
    void *parts;
    u8 unk38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct GphModel *FldObjGet(s32);
void ChrObjGetAngleOccOp(GphPart *, s32 *);
void ChrObjSetAngleOccOp(GphPart *, s32 *);
void ChrObjGetPositionOccOp(GphPart *, f32 *);
void ChrObjSetPositionOccOp(GphPart *, f32 *);
void ChrObjGetScaleOccOp(GphPart *, f32 *);
void ChrObjSetScaleOccOp(GphPart *, f32 *);

void OccPartPairForward(OccEntry *o) {
    OccPartPair *s = (( OccPartPair *)((u8 *)(o) + 0x20));
    GphPart *nodes[2];
    GphModel *e;
    s32 i;
    s32 j;
    s16 *part;

    part = s->part;
    e = FldObjGet((( OccPartPair *)((u8 *)(o) + 0x20))->id);
    for (i = 0; i < 2; i++) {
        if (*(s16 *)((i << 1) + (u8 *)part) == 0) {
            nodes[i] = ((void *)0);
        } else {
            nodes[i] = ChrModelFindPart(e, part[i]);
        }
        if (nodes[i] == ((void *)0)) {
            continue;
        }
        if (s->wait[i] > 0) {
            s->wait[i]--;
            continue;
        }
        {
            s16 n = s->count;
            if (s->done[i] >= n) {
                continue;
            }
        }
        if (s->done[i] >= 0) {
            switch (s->mode) {
            case 0: {
                s32 v[4];
                ChrObjGetAngleOccOp(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.i[j] != 0) {
                        if (i == 0) {
                            v[j] += s->step.i[j];
                        } else {
                            v[j] -= s->step.i[j];
                        }
                    }
                }
                ChrObjSetAngleOccOp(nodes[i], v);
                break;
            }
            case 1: {
                f32 v[4];
                ChrObjGetPositionOccOp(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.f[j] != 0.0f) {
                        if (i == 0) {
                            v[j] += s->step.f[j];
                        } else {
                            v[j] -= s->step.f[j];
                        }
                    }
                }
                ChrObjSetPositionOccOp(nodes[i], v);
                break;
            }
            case 2: {
                f32 v[4];
                ChrObjGetScaleOccOp(nodes[i], v);
                for (j = 0; j < 3; j++) {
                    if (s->step.f[j] != 0.0f) {
                        v[j] += s->step.f[j];
                    }
                }
                ChrObjSetScaleOccOp(nodes[i], v);
                break;
            }
            }
        }
        s->done[i]++;
    }
    if (s->done[0] == s->count && (nodes[1] == ((void *)0) || s->done[1] == s->done[0])) {
        o->timer = 0;
    } else {
        o->timer = s->count;
    }
}
