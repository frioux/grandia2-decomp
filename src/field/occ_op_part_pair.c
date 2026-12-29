/* Occasion handler: moving a pair of parts. Alone: it was built without the first scheduling pass. */
#pragma nosched
#include "common.h"
#include "field_occ.h"
#include "field_party.h"
#include "field_gph.h"

FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);
FieldActorModel *FldObjGet(s32);
void ChrObjGetAngleOccOp(FieldModelPart *, s32 *);
void ChrObjSetAngleOccOp(FieldModelPart *, s32 *);
void ChrObjGetPositionOccOp(FieldModelPart *, f32 *);
void ChrObjSetPositionOccOp(FieldModelPart *, f32 *);
void ChrObjGetScaleOccOp(FieldModelPart *, f32 *);
void ChrObjSetScaleOccOp(FieldModelPart *, f32 *);

/* moves the two parts a step each, in opposite directions, the second lagging behind */
void OccPartPairForward(OccEntry *o) {
    OccPartPair *s = (&o->params.partPair);
    FieldModelPart *nodes[2];
    FieldActorModel *e;
    s32 i;
    s32 j;
    s16 *part = s->part;

    e = FldObjGet(o->params.partPair.id);
    for (i = 0; i < 2; i++) {
        /* matching quirk: the test names the field, the call goes through the
           pointer */
        if (o->params.partPair.part[i] == 0) {
            nodes[i] = NULL;
        } else {
            nodes[i] = ChrModelFindPart(e, part[i]);
        }
        if (nodes[i] == NULL) {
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
            case OCC_PAIR_ANGLE: {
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
            case OCC_PAIR_POSITION: {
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
            case OCC_PAIR_SCALE: {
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
    if (s->done[0] == s->count && (nodes[1] == NULL || s->done[1] == s->done[0])) {
        o->timer = 0;
    } else {
        o->timer = s->count;
    }
}
