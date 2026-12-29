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

AlphaModel *FldObjGet(s16);
AlphaChr *ChrTenantGet(s16);
AlphaChr *PartyGetMemberById(s16);
s32 FldLensFlareGetLevel(void);
void FldLensFlareSetLevel(s16);
void OccEnd(OccEntry *);
void OccInterpVec(OccEntry *, f32 *);

void OccAlphaForwardStart(OccEntry *obj) {
    OccAlpha *s = (OccAlpha *)((u8 *)(obj) + 0x20);
    s32 val = -1;
    AlphaModel *h = 0;
    AlphaChr *e;

    switch (((OccAlpha *)((u8 *)(obj) + 0x20))->target) {
    case 0:
        h = FldObjGet(s->id);
        if (h != 0) {
            val = h->alpha;
        }
        break;
    case 1:
        e = ChrTenantGet(s->id);
        if (e != 0) {
            h = e->model;
            if (h != 0) {
                val = h->alpha;
            }
        }
        break;
    case 2:
        e = PartyGetMemberById(s->id);
        if (e != 0) {
            h = e->model2;
            if (h != 0) {
                val = h->alpha;
            }
        }
        break;
    case 3:
        val = FldLensFlareGetLevel();
        break;
    }
    if (val == -1) {
        OccEnd(obj);
        return;
    }
    switch (s->ease) {
    case 0:
        s->delta[1] = 0;
        s->delta[0] = s->to[0];
        s->delta[2] = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        s->from[0] = val;
        s->count = 0;
        s->delta[0] = s->to[0] - (f32)val;
        break;
    }
    obj->timer = s->time;
    if (s->target != 3) {
        if (obj->flags & 0x200) {
            h->blend |= 1;
        } else {
            h->blend &= ~1;
        }
    }
}
