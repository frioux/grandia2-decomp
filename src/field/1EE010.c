#include "common.h"
#include "field_occ.h"

typedef struct VisModel {
    s32 unk0;
    s32 flags;
} VisModel;

typedef struct VisPart {
    s32 unk0;
    u32 flags;
} VisPart;

typedef struct OccVis {
    s16 id;
    s16 part;
    s16 last;
    s16 occ;
    f32 min;
    f32 max;
    f32 min2;
    f32 max2;
    s32 unk18;
    s16 state;
} OccVis;

extern s32 gCamAnglePitch;
extern s32 gCamAngleYaw;
VisModel *FldObjGet(s32);
VisPart *ChrModelFindPart(VisModel *, s32);
s32 EvtAreaGetResult(s32);

void OccCamAngleHideForward(OccEntry *o) {
    OccVis *s = (OccVis *)o->params.raw;
    f32 ang;
    f32 lo;
    f32 hi;
    s32 show;
    s32 i;

    show = 1;
    if (s->occ >= 0) {
        if (EvtAreaGetResult(s->occ) & 1) {
            show = 0;
        }
    }
    if ((o->flags & 0x200) && show == 1) {
        ang = gCamAnglePitch * 360.0 / 65536.0;
        lo = s->min;
        hi = s->max;
        if (lo > hi) {
            if (0.0f <= ang) {
                if (lo <= ang) {
                    show = 0;
                }
            } else {
                goto up1;
            }
        } else if (lo <= ang) {
        up1:
            if (ang <= hi) {
                show = 0;
            }
        }
    }
    if ((o->flags & 0x400) && show == 1) {
        ang = gCamAngleYaw * 360.0 / 65536.0;
        lo = s->min2;
        hi = s->max2;
        if (lo > hi) {
            if (0.0f <= ang) {
                if (lo <= ang) {
                    show = 0;
                }
            } else {
                goto up2;
            }
        } else if (lo <= ang) {
        up2:
            if (ang <= hi) {
                show = 0;
            }
        }
    }
    if (s->state != show) {
        s->state = show;
        if (o->flags & 0x100) {
            VisModel *m = FldObjGet(s->id);
            if (m != 0) {
                for (i = s->part; i <= s->last; i++) {
                    VisPart *p = ChrModelFindPart(m, i);
                    if (p != 0) {
                        if (show == 0) {
                            p->flags |= 8;
                        } else {
                            p->flags &= ~8;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i <= s->last; i++) {
                VisModel *m = FldObjGet(s->id + i);
                if (m != 0) {
                    if (show == 0) {
                        m->flags |= 8;
                    } else {
                        m->flags &= ~8;
                    }
                }
            }
        }
    }
}
