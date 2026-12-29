#include "common.h"

typedef struct AlphaModel {
    u8 pad0[0x34];
    u16 blend;
    u8 alpha;
} AlphaModel;

typedef struct AlphaChr {
    u8 pad0[0xC];
    AlphaModel *model;
    u8 pad10[0x14];
    AlphaModel *model2;
} AlphaChr;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccAlpha {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    f32 to[3];
    u8 pad18[0xC];
    f32 from[3];
    f32 delta[3];
    s16 count;
} OccAlpha;

AlphaModel *FldObjGet(s32);
AlphaChr *ChrTenantGet(s32);
AlphaChr *PartyGetMemberById(s16);
s32 FldLensFlareGetLevel(void);
void FldLensFlareSetLevel(s16);
void OccEnd(OccEntry *);
void OccInterpVec(OccEntry *, f32 *);

void OccAlphaUpdate(OccEntry *obj) {
    OccAlpha *a = (OccAlpha *)((u8 *)(obj) + 0x20);
    f32 v[4];
    s32 i;

    switch (a->ease) {
    case 0:
        if (obj->state == 4) {
            v[0] = a->delta[0];
        } else {
            v[0] = -a->delta[0];
        }
        switch (a->target) {
        case 0:
            for (i = 0; i <= a->last; i++) {
                AlphaModel *m = FldObjGet(a->id + i);
                if (m != 0) {
                    m->alpha = m->alpha + v[0];
                }
            }
            break;
        case 1:
            for (i = 0; i < a->last + 1; i++) {
                AlphaChr *e = ChrTenantGet(a->id + i);
                if (e != 0) {
                    e->model->alpha = e->model->alpha + v[0];
                }
            }
            break;
        case 2: {
            AlphaChr *e = PartyGetMemberById(a->id);
            if (e != 0) {
                e->model2->alpha = e->model2->alpha + v[0];
            }
            break;
        }
        case 3:
            FldLensFlareSetLevel(FldLensFlareGetLevel() + v[0]);
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(obj, v);
        switch (((OccAlpha *)((u8 *)(obj) + 0x20))->target) {
        case 0:
            FldObjGet(a->id)->alpha = v[0];
            break;
        case 1:
            ChrTenantGet(a->id)->model->alpha = v[0];
            break;
        case 2:
            PartyGetMemberById(a->id)->model2->alpha = v[0];
            break;
        case 3:
            FldLensFlareSetLevel(v[0]);
            break;
        }
        break;
    }
}
