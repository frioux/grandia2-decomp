#include "common.h"
#include "field_occ.h"

void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);

void OccFrameAnimForwardStart(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (model == 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
    p->wait = 0;
    p->loop = p->texture + 1;
    p->end = p->texture + p->count;
    p->frame = p->texture + p->start + 1;
    ChrModelSwapTexture(model, p->texture, p->frame);
}
