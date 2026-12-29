/* Occasion handler: moving a pair of parts back. Alone: built without the first scheduling pass. */
#pragma nosched
#include "common.h"
#include "field_occ.h"
#include "field_model.h"
#include "field_gph.h"

ChrModel *FldObjGet(s32);
void ChrObjGetAngleOccOp(FieldNode *, s32 *);
void ChrObjSetAngleOccOp(FieldNode *, s32 *);
void ChrObjGetPositionOccOp(FieldNode *, f32 *);
void ChrObjSetPositionOccOp(FieldNode *, f32 *);
void ChrObjGetScaleOccOp(FieldNode *, f32 *);
void ChrObjSetScaleOccOp(FieldNode *, f32 *);

void OccPartPairBackward(OccEntry *o) {
    OccPartPair *s = (&o->params.partPair);
    FieldNode *nodes[2];
    ChrModel *e;
    s32 i;
    s32 j;
    s16 *part;

    part = s->part;
    e = FldObjGet(o->params.partPair.id);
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
                            v[j] -= s->step.i[j];
                        } else {
                            v[j] += s->step.i[j];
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
                            v[j] -= s->step.f[j];
                        } else {
                            v[j] += s->step.f[j];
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
                        v[j] -= s->step.f[j];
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
